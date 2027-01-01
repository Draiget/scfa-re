// A path a setting names must stand there: a pattern in a lint setting, an ignore file or the attributes
// Of the repository that matches no file governs nothing, and the files it was meant for walk past it.
import path from 'node:path';
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord } from '#checks/record.ts';
import { readText } from './files.ts';

/** A JSONC text without its comments. */
const uncommented = (text: string): string => {
  let out = '';
  let at = 0;
  while (at < text.length) {
    const char = text[at] ?? '';
    const next = text[at + 1] ?? '';
    if (char === '"') {
      const end = text.indexOf('"', at + 1);
      const stop = end === -1 ? text.length : end + 1;
      out += text.slice(at, stop);
      at = stop;
    } else if (char === '/' && next === '/') {
      const end = text.indexOf('\n', at);
      at = end === -1 ? text.length : end;
    } else if (char === '/' && next === '*') {
      const end = text.indexOf('*/', at + 2);
      at = end === -1 ? text.length : end + 2;
    } else {
      out += char;
      at += 1;
    }
  }
  return out;
};

/** The path patterns a setting of this shape names, under the keys that hold them. */
const patternsIn = (value: unknown, keys: readonly string[]): readonly string[] => {
  const record = asRecord(value);
  const own = keys.flatMap((key) => asList(record[key]).map(String));
  const nested = asList(record['overrides']).flatMap((one) => patternsIn(one, keys));
  return [...own, ...nested];
};

const globOf = (pattern: string): RegExp => {
  let escaped = '';
  for (let at = 0; at < pattern.length; at += 1) {
    const char = pattern[at] ?? '';
    if (char === '*' && pattern[at + 1] === '*') {
      escaped += '.*';
      at += 1;
    } else if (char === '*') {
      escaped += '[^/]*';
    } else {
      escaped += char.replaceAll(/[.*+?^${}()|[\]\\]/gu, String.raw`\$&`);
    }
  }
  return new RegExp(`^${escaped}$`, 'u');
};

/** Folders only a tool makes: they may not stand there yet on a fresh checkout, so a pattern naming one can hold nothing yet. */
const TOOL_FOLDERS = new Set(['node_modules', 'dist', 'generated']);

/** A pattern that can hold: it is no negation, and it does not name a folder only a tool makes. */
const canHold = (pattern: string): boolean =>
  !pattern.startsWith('!') &&
  !TOOL_FOLDERS.has(pattern.replace(/^\//u, '').split('/')[0] ?? '') &&
  !pattern.split('/').some((part, index) => index === 0 && TOOL_FOLDERS.has(part));

interface Named {
  readonly patterns: readonly string[];
  readonly place: string;
  /** Names are taken with this before them, for a file that stands above the design folder. */
  readonly prefix: string;
}

const checkPatterns = ({ patterns, place, prefix }: Named, names: readonly string[]): readonly Finding[] =>
  patterns
    .filter((pattern) => canHold(pattern))
    .filter((pattern) => !names.some((name) => globOf(pattern).test(prefix + name)))
    .map((pattern) =>
      finding(place, `"${pattern}" matches no file; allowed: a pattern that stands for files that are there`),
    );

/** Every configured path of the design against the files that were found walking it. */
const checkConfiguredPaths = async (
  root: string,
  names: readonly string[],
  texts: ReadonlyMap<string, string>,
): Promise<readonly Finding[]> => {
  const fromJson = (place: string, keys: readonly string[]): Named => {
    const text = texts.get(place);
    if (text === undefined) {
      return { patterns: [], place, prefix: '' };
    }
    try {
      const parsed: unknown = JSON.parse(uncommented(text));
      return { patterns: patternsIn(parsed, keys), place, prefix: '' };
    } catch {
      return { patterns: [], place, prefix: '' };
    }
  };
  const fromLines = async (place: string, prefix: string): Promise<Named> => {
    try {
      const text = texts.get(place) ?? (await readText(path.join(root, place)));
      return {
        patterns: text
          .split('\n')
          .map((line) => line.trim())
          .filter((line) => line !== '' && !line.startsWith('#'))
          .map((line) => line.split(/\s+/u)[0] ?? ''),
        place,
        prefix,
      };
    } catch {
      return { patterns: [], place, prefix };
    }
  };
  const attributes = await fromLines('../.gitattributes', 'design/');
  const named: readonly Named[] = [
    fromJson('biome.jsonc', ['includes']),
    fromJson('.oxlintrc.jsonc', ['files', 'ignorePatterns']),
    fromJson('checks/settings/oxlint.jsonc', ['files', 'ignorePatterns']),
    await fromLines('.gitignore', ''),
    await fromLines('.ignore', ''),
    // Only the patterns of the design itself: the rest of the repository is not walked here.
    { ...attributes, patterns: attributes.patterns.filter((pattern) => pattern.startsWith('design/')) },
  ];
  return named.flatMap((one) => checkPatterns(one, names));
};

export { checkConfiguredPaths, globOf };
