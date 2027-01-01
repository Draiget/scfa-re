// Finds and reads the files of the design. One walk of a folder gives every name below it; the
// Files a check reads are taken from that one list, so no file is found twice in one run.
import { readFile, readdir } from 'node:fs/promises';
import type { Dirent } from 'node:fs';
import path from 'node:path';

interface SourceFile {
  /** The path from the folder of the design. */
  readonly name: string;
  readonly text: string;
}

/** Reads the text of a file by its whole path. */
type ReadText = (file: string) => Promise<string> | string;

/** A checkout on Windows can end the lines its own way, which is no other text. */
const readText = async (file: string): Promise<string> => {
  const text = await readFile(file, 'utf8');
  return text.replaceAll('\r\n', '\n');
};

/** `separator` is the one that the system puts between two folders. */
const slashed = (name: string, separator: string = path.sep): string => name.replaceAll(separator, '/');

/**
 * Written by others, or put together from files that are checked: only at the root of the walk.
 * A folder of one of these names below a part or a level is ordinary source and is walked.
 */
const isForeign = (name: string): boolean => ['dist', 'node_modules'].includes(name.split('/')[0] ?? '');

/** The entries of a folder; none when the folder is not there. */
const entriesOf = async (folder: string): Promise<readonly Dirent[] | undefined> => {
  try {
    return await readdir(folder, { withFileTypes: true });
  } catch (error) {
    if (error instanceof Error && 'code' in error && error.code === 'ENOENT') {
      return undefined;
    }
    throw error;
  }
};

/** Every entry below the folders, files and links alike, whatever their names; a folder that is not there gives none. */
const scanNames = async (root: string, folders: readonly string[]): Promise<readonly string[]> => {
  const found: string[] = [];
  const visit = async (folder: string): Promise<void> => {
    const entries = await entriesOf(folder);
    if (entries === undefined) {
      return;
    }
    await Promise.all(
      entries.map(async (entry) => {
        const full = path.join(folder, entry.name);
        const name = slashed(path.relative(root, full));
        if (entry.isDirectory()) {
          if (!isForeign(name)) {
            await visit(full);
          }
        } else {
          found.push(name);
        }
      }),
    );
  };
  await Promise.all(
    folders.map(async (folder) => {
      await visit(path.join(root, folder));
    }),
  );
  return found.toSorted();
};

/** The names of the files below the folders whose name ends in one of the endings, in the order of the names. */
const namesIn = async (
  root: string,
  folders: readonly string[],
  endings: readonly string[],
): Promise<readonly string[]> => {
  const scanned = await scanNames(root, folders);
  return scanned.filter((name) =>
    folders.some(
      (folder) =>
        (folder === '.' || name.startsWith(`${folder}/`) || name.startsWith(folder)) &&
        endings.some((ending) => name.endsWith(ending)),
    ),
  );
};

/** Every entry below the folder, whatever their names. */
const allNames = async (root: string): Promise<readonly string[]> => await scanNames(root, ['.']);

/** Every file below the folders whose name ends in one of the endings, in the order of the names. */
const filesIn = async (
  root: string,
  folders: readonly string[],
  endings: readonly string[],
): Promise<readonly SourceFile[]> => {
  const names = await namesIn(root, folders, endings);
  return await Promise.all(names.map(async (name) => ({ name, text: await readText(path.join(root, name)) })));
};

export { allNames, filesIn, isForeign, namesIn, readText, scanNames, slashed };
export type { ReadText, SourceFile };
