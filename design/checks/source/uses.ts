// Nothing lies in the source that nothing takes, and nothing is built of what its level does not allow. The style sheets
// Of the parts take the tokens; a value that waits for its
// Part stands in planned.json under the name of that part, and the entry goes when the part comes.
import type { Finding } from '#checks/finding.ts';
import { finding } from '#checks/finding.ts';
import type { SourceFile } from '#checks/files/files.ts';
import { importsResolved, placeOfImport, usesOf } from '#checks/generate/web/part-uses.ts';
import { checkBuiltOf } from '#checks/source/sense/built-of.ts';
import { asList, asRecord } from '#checks/record.ts';
import { refuse } from '#checks/source/refusal.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { referencesOf } from '#checks/source/values.ts';

const PLANNED = 'planned.json';

type Everything = Pick<CheckedSource, 'definitions' | 'documents' | 'levels' | 'parts' | 'texts'>;

const checkPlanned = (all: Everything, taken: ReadonlySet<string>): readonly Finding[] => {
  const document = all.documents.get(PLANNED);
  if (document === undefined) {
    return [];
  }
  const known = new Set(all.definitions.all.map(({ name }) => name));
  const seen = new Set<string>();
  return Object.entries(asRecord(asRecord(document.value)['parts'])).flatMap(([part, names]) => {
    if (all.parts.some(({ path }) => path === part)) {
      return [refuse({ allowed: 'parts that are not there yet', document, keys: ['parts', part] })];
    }
    return asList(names).flatMap((given, index) => {
      const name = String(given);
      const isWaiting = known.has(name) && !taken.has(name) && !seen.has(name);
      seen.add(name);
      const allowed = 'a token that is there, that nothing takes yet and that stands here once';
      return isWaiting ? [] : [refuse({ allowed, document, keys: ['parts', part, String(index)] })];
    });
  });
};

const checkUnusedTokens = (all: Everything, taken: ReadonlySet<string>): readonly Finding[] => {
  const { parts } = asRecord(all.documents.get(PLANNED)?.value);
  const planned = Object.values(asRecord(parts));
  const used = new Set([...taken, ...planned.flatMap((names) => asList(names).map(String))]);
  for (const definition of all.definitions.all) {
    for (const name of referencesOf(definition)) {
      used.add(name);
    }
  }
  const unused = Map.groupBy(
    all.definitions.all.filter(({ name }) => !used.has(name)),
    ({ name }) => name,
  );
  return [...unused.values()].flatMap(([first]) =>
    first === undefined
      ? []
      : [
          refuse({
            allowed: `what something takes, or its name in ${PLANNED}`,
            document: first.document,
            keys: first.keys,
          }),
        ],
  );
};

const PALETTE = 'foundations/tokens/palette/';

type TokenClass = 'own' | 'palette' | 'purpose' | 'theme' | 'typeface' | 'other';

/** The folders a token class stands in, in the order they are told apart. */
const CLASSES: readonly (readonly [prefix: string, tokenClass: TokenClass])[] = [
  [PALETTE, 'palette'],
  ['foundations/tokens/purpose/', 'purpose'],
  ['foundations/themes/', 'theme'],
  ['foundations/typeface/', 'typeface'],
];

const classOf = ({
  document,
  ofPart,
}: {
  readonly document: { readonly name: string };
  readonly ofPart: string | undefined;
}): TokenClass => {
  if (ofPart !== undefined) {
    return 'own';
  }
  const { name } = document;
  const found = CLASSES.find(([prefix]) => name.startsWith(prefix));
  return found?.[1] ?? 'other';
};

const REFERRING = /^\{(?<name>[a-z][a-z0-9-]*)\}$/u;

/** A part takes tokens by what they are for and its own tokens, never the raw palette: only purpose tokens and themes are made from the palette. */
const checkTokenUse = (all: Everything): readonly Finding[] => {
  const byName = Map.groupBy(all.definitions.all, ({ name }) => name);
  const isPalette = (name: string): boolean => {
    const targets = byName.get(name) ?? [];
    return targets.length > 0 && targets.every((one) => classOf(one) === 'palette');
  };
  const allowed = 'tokens by what they are for, and its own tokens, not the palette';
  const fromTokens = all.definitions.all.flatMap((definition) =>
    definition.ofPart === undefined
      ? []
      : referencesOf(definition)
          .filter((name) => isPalette(name))
          .map((_name) => refuse({ allowed, document: definition.document, keys: [...definition.keys, '$value'] })),
  );
  const fromDefaults = all.parts.flatMap((part) => {
    const found: Finding[] = [];
    const walk = (value: unknown, keys: readonly string[]): void => {
      if (typeof value === 'string') {
        const name = REFERRING.exec(value)?.groups?.['name'];
        if (name !== undefined && isPalette(name)) {
          found.push(refuse({ allowed, document: part.document, keys }));
        }
      } else if (Array.isArray(value)) {
        for (const [index, one] of value.entries()) {
          walk(one, [...keys, String(index)]);
        }
      } else if (typeof value === 'object' && value !== null) {
        for (const [key, one] of Object.entries(value)) {
          walk(one, [...keys, key]);
        }
      }
    };
    walk(part.document.value, []);
    return found;
  });
  return [...fromTokens, ...fromDefaults];
};

/** Each of the words has a part that shows it. */
const checkTexts = ({ parts, texts }: Everything): readonly Finding[] => {
  const shown = new Set(
    parts.flatMap(({ properties, words }) => [...words, ...[...properties.values()].flatMap(({ samples }) => samples)]),
  );
  return texts.flatMap(({ document, keys, name }) =>
    shown.has(name) ? [] : [refuse({ allowed: 'words that a part says or names in its samples', document, keys })],
  );
};

/**
 * The drawing against the source: what its files take by anything they import or pass on is exactly its
 * `made-of`, in both directions. The source names the composition; the code is only ever checked against it.
 */
const checkComposition = (all: Everything, files: readonly SourceFile[]): readonly Finding[] => {
  const taken = usesOf(all.parts, files);
  return all.parts.flatMap((part) => {
    const drawn = taken.get(part.path) ?? [];
    const unlisted = drawn
      .filter((other) => !part.madeOf.includes(other))
      .map((other) =>
        finding(
          placeOfImport(files, part.path, other),
          `"${other}" stands there; allowed: the parts in made-of of ${part.document.name}`,
        ),
      );
    const undrawn = part.madeOf
      .map((other, index) => ({ index, other }))
      .filter(({ other }) => !drawn.includes(other))
      .map(({ index }) =>
        refuse({
          allowed: 'a part its drawing takes, as made-of names it',
          document: part.document,
          keys: ['made-of', String(index)],
        }),
      );
    return [...unlisted, ...undrawn];
  });
};

/** The kit knows no catalogue and no preview, and the preview knows no kit: judged by the resolved path of each taking. */
const checkBoundaries = (files: readonly SourceFile[]): readonly Finding[] => {
  const resolved = importsResolved(files);
  return files.flatMap(({ name }) => {
    const inKit = name.startsWith('web/') && !name.startsWith('web/catalogue/');
    const inPreview = name.startsWith('preview/');
    if (!inKit && !inPreview) {
      return [];
    }
    return (resolved.get(name) ?? [])
      .filter((one) => one.drawn)
      .flatMap((one) => {
        const outside = inKit && (one.resolved.startsWith('preview/') || one.resolved.startsWith('web/catalogue/'));
        const inside = inPreview && one.resolved.startsWith('web/');
        return outside || inside
          ? [
              finding(
                `${name}:${String(one.line)}`,
                `"${one.specifier}" resolves to ${one.resolved}; allowed: ${inKit ? 'the kit and what it is made of' : 'no part of the kit'}`,
              ),
            ]
          : [];
      });
  });
};

/** `taken` are the names of the tokens that the style sheets take. */
const checkUses = (all: Everything, taken: ReadonlySet<string>, files: readonly SourceFile[]): readonly Finding[] => [
  ...checkTokenUse(all),
  ...checkPlanned(all, taken),
  ...checkUnusedTokens(all, taken),
  ...checkTexts(all),
  ...checkComposition(all, files),
  ...checkBoundaries(files),
  ...checkBuiltOf({
    builtOf: new Map(all.parts.map((part) => [part.path, part.madeOf] as const)),
    levels: all.levels,
    parts: all.parts,
    placeOf: (part, to) => placeOfImport(files, part.path, to),
  }),
];

export { checkTokenUse, checkUses };
