// Which files are the source, and the digest that says whether what was made of them is still theirs.
import { createHash } from 'node:crypto';
import path from 'node:path';
import { filesIn } from '#checks/files/files.ts';
import type { SourceFile } from '#checks/files/files.ts';
import { SCHEMAS, validatorsOf } from './form.ts';
import type { Validators } from './form.ts';
import { readDocument } from './text.ts';

const SOURCE = 'source';

const isSchema = ({ name }: Pick<SourceFile, 'name'>): boolean => name.startsWith(SCHEMAS);

const digestOf = (files: readonly SourceFile[]): string => {
  const hash = createHash('sha256');
  for (const { name, text } of files) {
    hash.update(JSON.stringify([name, text]));
  }
  return hash.digest('hex');
};

/** Validators are made once for a run; that is the slow part of the check. */
const readSchemas = (files: readonly SourceFile[]): Validators => {
  const read = files.filter((file) => isSchema(file)).map((file) => readDocument(file));
  const [wrong] = read.flatMap(({ found }) => found);
  if (wrong !== undefined) {
    throw new Error(`${wrong.place}: ${wrong.says}`);
  }
  return validatorsOf(read.flatMap(({ document }) => document ?? []));
};

/** The files below the source, each by its path from there. */
const sourceFiles = async (root: string): Promise<readonly SourceFile[]> =>
  await filesIn(path.join(root, SOURCE), ['.'], ['.json']);

export { SOURCE, digestOf, isSchema, readSchemas, sourceFiles };
