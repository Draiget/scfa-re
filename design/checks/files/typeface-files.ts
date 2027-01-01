// The files of the typeface: each digest in files.json is the digest of its file, and each file draws every letter
// Of the source's own words and of one fixed line of Cyrillic, Polish and German letters. A cut file that lacks
// Letters, or one byte changed, is refused here, where nobody has to open a browser to see it.
import { createHash } from 'node:crypto';
import { readFile, readdir } from 'node:fs/promises';
import path from 'node:path';
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord, asText } from '#checks/record.ts';
import { cmapOf, isTrueType } from './typeface-cmap.ts';
import type { Cmap } from './typeface-cmap.ts';
import { FOLDER, checkInventory } from './typeface-inventory.ts';

const FIXED_LINE = 'ЙЁёж Łł ÄÖÜäöüß';

/** The radix the hexadecimal of a code point is shown in. */
const HEX_BASE = 16;

const digestOf = (bytes: Readonly<Uint8Array>): string => createHash('sha256').update(bytes).digest('hex');

interface ManifestFile {
  readonly digest: string;
  readonly name: string;
}

const manifestOf = (manifest: unknown): readonly ManifestFile[] =>
  asList(asRecord(manifest)['files']).map((given) => {
    const file = asRecord(given);
    return { digest: asText(file['digest']), name: asText(file['name']) };
  });

/** The cmap of a file that can be read; nothing when it cannot. */
const cmapOrUndefined = (bytes: Readonly<Uint8Array>): Cmap | undefined => {
  try {
    return cmapOf(bytes);
  } catch {
    return undefined;
  }
};

/** What one file of the manifest is refused for: its digest, its form, and the letters it does not draw. */
const fileFindings = (
  file: ManifestFile,
  bytesOf: ReadonlyMap<string, Readonly<Uint8Array>>,
  letters: ReadonlySet<string>,
): readonly Finding[] => {
  const { digest, name } = file;
  const place = `${FOLDER}/${name}`;
  const bytes = bytesOf.get(name);
  if (bytes === undefined) {
    return [finding(place, `is not there; allowed: ${digest} from files.json`)];
  }
  const wrongDigest =
    digestOf(bytes) === digest ? [] : [finding(place, `has another digest; allowed: ${digest} from files.json`)];
  if (!name.endsWith('.ttf')) {
    return wrongDigest;
  }
  if (!isTrueType(bytes)) {
    return [...wrongDigest, finding(place, 'is no TrueType file; allowed: a whole font file')];
  }
  const draws = cmapOrUndefined(bytes);
  if (draws === undefined) {
    return [...wrongDigest, finding(place, 'has no cmap table that can be read; allowed: a whole font file')];
  }
  const missing = [...letters].filter((letter) => !draws(letter.codePointAt(0) ?? 0));
  return [
    ...wrongDigest,
    ...missing.map((letter) =>
      finding(
        place,
        `has no drawing for ${letter} (U+${(letter.codePointAt(0) ?? 0).toString(HEX_BASE).toUpperCase()}); allowed: a drawing in every file of the typeface`,
      ),
    ),
  ];
};

interface CheckFonts {
  readonly bytesOf: ReadonlyMap<string, Readonly<Uint8Array>>;
  readonly letters: ReadonlySet<string>;
  readonly manifest: unknown;
  readonly present?: readonly string[];
}

const checkFonts = ({ bytesOf, letters, manifest, present = [...bytesOf.keys()] }: CheckFonts): readonly Finding[] => [
  ...checkInventory(manifest, present),
  ...manifestOf(manifest).flatMap((file) => fileFindings(file, bytesOf, letters)),
];

const englishIn = (value: unknown, letters: Set<string>): void => {
  if (typeof value === 'string') {
    return;
  }
  if (Array.isArray(value)) {
    for (const one of value) {
      englishIn(one, letters);
    }
    return;
  }
  if (typeof value === 'object' && value !== null) {
    for (const [key, one] of Object.entries(value)) {
      if (key === 'english' && typeof one === 'string') {
        for (const letter of one) {
          letters.add(letter);
        }
      } else {
        englishIn(one, letters);
      }
    }
  }
};

interface GivenFile {
  readonly name: string;
  readonly text: string;
}

/** The manifest as it stands, or the finding that refuses it when it cannot be read. */
type ManifestRead = { readonly manifest: unknown } | { readonly refusal: Finding };

/** The manifest of the typeface, from the texts already read in this run when given, else from its file. */
const manifestIn = async (folder: string, given: readonly GivenFile[]): Promise<ManifestRead> => {
  try {
    const text =
      given.find(({ name }) => name === `${FOLDER}/files.json`)?.text ??
      (await readFile(path.join(folder, 'files.json'), 'utf8'));
    return { manifest: JSON.parse(text) as unknown };
  } catch {
    return { refusal: finding(`${FOLDER}/files.json`, 'cannot be read; allowed: the manifest of the typeface files') };
  }
};

/** The bytes of the files the manifest names; a file that cannot be read stands as no bytes. */
const bytesOfFiles = async (folder: string, manifest: unknown): Promise<ReadonlyMap<string, Uint8Array>> => {
  const entries = await Promise.all(
    manifestOf(manifest).map(async ({ name }): Promise<readonly [string, Uint8Array]> => {
      try {
        return [name, await readFile(path.join(folder, name))] as const;
      } catch {
        return [name, new Uint8Array(0)] as const;
      }
    }),
  );
  return new Map(entries);
};

/** The letters of the words in these texts; a text that cannot be read stands for the `?` it would hide. */
const collectLetters = (texts: readonly (string | undefined)[], letters: Set<string>): void => {
  for (const text of texts) {
    if (text === undefined) {
      letters.add('?');
    } else {
      try {
        englishIn(JSON.parse(text) as unknown, letters);
      } catch {
        letters.add('?');
      }
    }
  }
};

/** The letters the words use, and the fixed line: from the texts already read when given, else from their files. */
const lettersOf = async (root: string, given: readonly GivenFile[]): Promise<ReadonlySet<string>> => {
  const letters = new Set<string>(FIXED_LINE);
  if (given.length > 0) {
    collectLetters(
      given.filter(({ name }) => name.startsWith('source/foundations/words/')).map(({ text }) => text),
      letters,
    );
  } else {
    const words = path.join(root, 'source/foundations/words');
    const listed = await readdir(words, { recursive: true });
    const names = listed.filter((name): name is string => typeof name === 'string' && name.endsWith('.json'));
    const texts = await Promise.all(
      names.map(async (name) => {
        try {
          return await readFile(path.join(words, name), 'utf8');
        } catch {
          return '';
        }
      }),
    );
    collectLetters(texts, letters);
  }
  return letters;
};

/** The names in a folder; the names already known when the folder cannot be read. */
const presentIn = async (folder: string, names: readonly string[]): Promise<readonly string[]> => {
  try {
    return await readdir(folder);
  } catch {
    return names;
  }
};

/**
 * The check as it stands on disk below `root`: the manifest, its files, and the letters of the words.
 * The texts of the manifest and the words come from the files already read in this run when given.
 */
const checkFontsIn = async (root: string, given: readonly GivenFile[] = []): Promise<readonly Finding[]> => {
  const folder = path.join(root, FOLDER);
  const read = await manifestIn(folder, given);
  if ('refusal' in read) {
    return [read.refusal];
  }
  const { manifest } = read;
  const bytesOf = await bytesOfFiles(folder, manifest);
  const letters = await lettersOf(root, given);
  const present = await presentIn(folder, [...bytesOf.keys()]);
  return checkFonts({ bytesOf, letters, manifest, present });
};

export { FIXED_LINE, checkFonts, checkFontsIn, digestOf };
export { cmapOf } from './typeface-cmap.ts';
