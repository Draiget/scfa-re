// The real source with one thing changed, for the tests of the four gates. Each planted fault is a mistake that somebody
// Could make in a file, written the way they would write it.
import path from 'node:path';
import type { SourceFile } from '#checks/files/files.ts';
import { readSchemas, sourceFiles } from '#checks/source/source-files.ts';
import { checkSource } from '#checks/source/source.ts';
import type { SourceResult } from '#checks/source/source.ts';

/** One place in one file, written differently. */
interface Change {
  readonly file: string;
  /** What stands there now; its first place is the one that is changed. */
  readonly from: string;
  readonly to: string;
}

const ROOT = path.resolve(import.meta.dirname, '../..');
const FILES = await sourceFiles(ROOT);
const VALIDATORS = readSchemas(FILES);

const textOf = (name: string): string => {
  const file = FILES.find((one) => one.name === name);
  if (file === undefined) {
    throw new Error(`the source has no file ${name}`);
  }
  return file.text;
};

/** A fault that is not planted would let its test prove nothing. */
const planted = ({ file, from, to }: Change): string => {
  const text = textOf(file);
  if (!text.includes(from)) {
    throw new Error(`${file} holds no ${from} any more; plant the fault elsewhere`);
  }
  return text.replace(from, () => to);
};

const checkWith = (files: readonly SourceFile[]): SourceResult => checkSource(files, VALIDATORS);

/** The file keeps its place: a planted edit, and nothing else, is what the gates then judge. */
const withText = (name: string, text: string): readonly SourceFile[] =>
  FILES.map((one) => (one.name === name ? { name, text } : one));

const checkChange = (change: Change): SourceResult => checkWith(withText(change.file, planted(change)));

const lineOf = (text: string, marker: string): number => text.slice(0, text.indexOf(marker)).split('\n').length;

export { FILES, ROOT, checkChange, checkWith, lineOf, planted, withText };
export type { Change };
