// Which parts a part is made of is named in the source, in `made-of`. This file only reads the drawing:
// Every import and re-export of the web is resolved by its real path — an alias of the packages, a relative
// Path, or a name that stands in the package — and followed through the files it lands in, so that what a
// Part takes cannot hide behind another spelling or behind a file that passes it on. A type alone draws nothing.
import path from 'node:path';
import type { SourceFile } from '#checks/files/files.ts';
import type { Part } from '#checks/source/parts.ts';
import { clausesIn } from './import-clause.ts';

const CODE = 'web/';
const PART_LEVELS = new Set(['primitives', 'components', 'widgets', 'layouts', 'screens']);

/** One taking of another module: where it is resolved, as written, and the line of the taking. */
interface TakenImport {
  /** The path from the folder of the design the specifier resolves to. */
  readonly resolved: string;
  readonly drawn: boolean;
  readonly line: number;
  readonly specifier: string;
}

/** The specifiers of the packages, as `package.json` and the preview's own declare them. */
const ALIASES: readonly (readonly [prefix: string, into: string])[] = [
  ['#parts/', 'web/'],
  ['#catalogue/', 'web/catalogue/'],
  ['#generated/', 'generated/web/'],
  ['#testing/', 'web/testing/'],
  ['#preview/', 'preview/'],
  ['@scfa-design/preview/', 'preview/'],
];

/** Where a specifier through an alias stands; nothing when no alias takes it. */
const aliasTargetOf = (specifier: string): string | undefined => {
  for (const [prefix, into] of ALIASES) {
    if (specifier.startsWith(prefix)) {
      return into + specifier.slice(prefix.length);
    }
  }
  return undefined;
};

/** Where a specifier that names its place itself stands: a named module, or a path beside the file that takes it. */
const namedTargetOf = (fromName: string, specifier: string): string | undefined => {
  if (specifier === '#drawing') {
    return 'web/foundations/icons/drawing/drawing.tsx';
  }
  if (specifier === '@scfa-design/preview') {
    return 'preview/index.ts';
  }
  return specifier.startsWith('./') || specifier.startsWith('../')
    ? path.posix.normalize(path.posix.join(path.posix.dirname(fromName), specifier))
    : undefined;
};

const resolveIn = (fromName: string, specifier: string, known: ReadonlySet<string>): string => {
  const candidate = aliasTargetOf(specifier) ?? namedTargetOf(fromName, specifier);
  if (candidate === undefined) {
    return specifier;
  }
  for (const suffix of ['', '.ts', '.tsx', '/index.ts', '/index.tsx']) {
    if (known.has(candidate + suffix)) {
      return candidate + suffix;
    }
  }
  return candidate;
};

const importsIn = (file: SourceFile, known: ReadonlySet<string>): readonly TakenImport[] =>
  clausesIn(file).map((one) => ({ ...one, resolved: resolveIn(file.name, one.specifier, known) }));

/** The segment of the file itself in a resolved path: after `web`, the level, the group and the part. */
const FILE_SEGMENT = 4;

/** The part path a resolved path belongs to, such as `primitives/interaction/pressable`; none for something else. */
const partPathOf = (resolved: string): string | undefined => {
  const parts = resolved.split('/');
  return parts[0] === 'web' && parts.length > FILE_SEGMENT && PART_LEVELS.has(parts[1] ?? '')
    ? parts.slice(1, FILE_SEGMENT).join('/')
    : undefined;
};

const isCodeOf = (name: string): boolean =>
  name.startsWith(CODE) && (name.endsWith('.ts') || name.endsWith('.tsx')) && !name.includes('.test.');

/**
 * The parts a part is made of, by its drawing: the drawn takings of its own files, followed through the
 * files they land in until a part is reached. A re-export a file passes on is followed like an import.
 */
const usesOf = (parts: readonly Part[], files: readonly SourceFile[]): ReadonlyMap<string, readonly string[]> => {
  const byName = new Map(files.map((file) => [file.name, file]));
  const known = new Set(byName.keys());
  const cache = new Map<string, readonly TakenImport[]>();
  const importsOf = (name: string): readonly TakenImport[] => {
    const hit = cache.get(name);
    if (hit !== undefined) {
      return hit;
    }
    const file = byName.get(name);
    const taken = file === undefined ? [] : importsIn(file, known);
    cache.set(name, taken);
    return taken;
  };
  return new Map(
    parts.map((part) => {
      const queue = files
        .filter(({ name }) => name.startsWith(`${CODE}${part.path}/`) && isCodeOf(name))
        .map(({ name }) => name);
      const seen = new Set<string>();
      const taken = new Set<string>();
      for (const name of queue) {
        if (!seen.has(name)) {
          seen.add(name);
          for (const one of importsOf(name)) {
            const other = one.drawn ? partPathOf(one.resolved) : undefined;
            if (other !== undefined && other !== part.path) {
              taken.add(other);
            } else if (one.drawn && byName.has(one.resolved) && !seen.has(one.resolved)) {
              queue.push(one.resolved);
            }
          }
        }
      }
      return [part.path, [...taken].toSorted()] as const;
    }),
  );
};

/** The drawn takings of every file, resolved: for the boundary between the kit, the catalogue and the preview. */
const importsResolved = (files: readonly SourceFile[]): ReadonlyMap<string, readonly TakenImport[]> => {
  const known = new Set(files.map(({ name }) => name));
  return new Map(
    files
      .filter(({ name }) => name.endsWith('.ts') || name.endsWith('.tsx'))
      .map((file) => [file.name, importsIn(file, known)] as const),
  );
};

/** What the web is given: which parts a part is made of, as the source names them. */
const partUses = (parts: readonly Part[]): string =>
  `export const madeOf = ${JSON.stringify(Object.fromEntries(parts.map((part) => [part.path, part.madeOf])), undefined, 2)} as const;\n`;

/** The place of the taking by which one element is built of another, as `file:line`. */
const placeOfImport = (files: readonly SourceFile[], fromPath: string, toPath: string): string => {
  const known = new Set(files.map(({ name }) => name));
  for (const file of files) {
    if (file.name.startsWith(`${CODE}${fromPath}/`)) {
      const hit = importsIn(file, known).find((one) => one.drawn && partPathOf(one.resolved) === toPath);
      if (hit !== undefined) {
        return `${file.name}:${String(hit.line)}`;
      }
    }
  }
  return `${CODE}${fromPath}:1`;
};

/** The part paths one file takes, drawn ones only. */
const takenIn = (file: SourceFile, known: ReadonlySet<string> = new Set([file.name])): readonly string[] =>
  importsIn(file, known).flatMap((one) => {
    const taken = one.drawn ? partPathOf(one.resolved) : undefined;
    return taken === undefined ? [] : [taken];
  });

export { importsIn, importsResolved, partPathOf, partUses, placeOfImport, resolveIn, takenIn, usesOf };
export type { TakenImport };
