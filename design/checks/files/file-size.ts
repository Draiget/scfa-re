// No file of the design is longer than the limit in settings/file-size.json. Who reads a file by pages misses what
// Lies on a later page, so a change made there goes wrong without a sign. Characters are counted, as they are the same on
// Every system. Lines say nothing about the length. A file that is too long has two
// Topics: cut it there. The limit is never raised for one file; the page that the settings name says how it is changed.
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import { asRecord } from '#checks/record.ts';
import type { SourceFile } from './files.ts';

interface SizeLimit {
  readonly characters: number;
  /** The place on the page of decisions. */
  readonly why: string;
}

const SETTING = 'checks/settings/file-size.json';
const FIELDS = ['$description', 'characters', 'why'];

/** Reads the limit; anything but its one number, its sentence and its link is refused. */
const sizeLimitOf = (text: string): SizeLimit => {
  const setting = asRecord(JSON.parse(text));
  const { characters, why } = setting;
  const other = Object.keys(setting).find((key) => !FIELDS.includes(key));
  if (other !== undefined) {
    throw new Error(`${SETTING}: ${other} stands there; allowed: ${FIELDS.join(', ')}`);
  }
  if (typeof characters !== 'number' || !Number.isInteger(characters) || characters <= 0) {
    throw new Error(`${SETTING}: characters: ${JSON.stringify(characters)} stands there; allowed: a whole number`);
  }
  if (typeof why !== 'string') {
    throw new TypeError(`${SETTING}: why: allowed: the link to the decision`);
  }
  return { characters, why };
};

/** Unicode characters; the end of a line counts as one on every system. */
const charactersIn = (text: string): number => text.replaceAll('\r\n', '\n').replaceAll(/./gsu, 'x').length;

const checkFileSizes = (files: readonly SourceFile[], { characters, why }: SizeLimit): readonly Finding[] =>
  files.flatMap(({ name, text }) => {
    const size = charactersIn(text);
    return size <= characters
      ? []
      : [
          finding(
            name,
            `has ${String(size)} characters; allowed: ${String(characters)}. Cut it by topic, one topic for each file, and do not raise the limit for one file: ${why}`,
          ),
        ];
  });

export { SETTING, charactersIn, checkFileSizes, sizeLimitOf };
export type { SizeLimit };
