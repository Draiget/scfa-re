// Reads design/ once, and checks what stands in every file of it: its size, its topic, and the four gates of the source.
import path from 'node:path';
import { SETTING, sizeLimitOf } from './files/file-size.ts';
import { checkEveryFile } from './files/file-checks.ts';
import { readText, scanNames } from './files/files.ts';
import type { SourceFile } from './files/files.ts';
import { ENDINGS } from './files/forms.ts';
import type { Finding } from './finding.ts';
import type { CheckedSource } from './source/checked-source.ts';
import { SOURCE, readSchemas } from './source/source-files.ts';
import { checkSource } from './source/source.ts';

const PAGES = '../docs/development/design-preview';

/** Only a tool writes them, in the one folder of generated files, and no search shows them. */
const isGenerated = (name: string): boolean => name.startsWith('generated/') || name === 'package-lock.json';

interface Read {
  readonly files: readonly SourceFile[];
  readonly found: readonly Finding[];
  /** Missing when a gate has refused something. */
  readonly source?: CheckedSource;
}

/**
 * One walk gives every name; the texts are read once from it, generated files set aside before reading.
 * Every file below `source/` goes to the source gate, which refuses the kinds it has no place for.
 */
const readDesign = async (root: string): Promise<Read> => {
  const scanned = [...(await scanNames(root, ['.'])), ...(await scanNames(root, [PAGES]))].toSorted();
  const names = scanned.filter((name) => !isGenerated(name));
  const files = await Promise.all(
    names
      .filter((name) => ENDINGS.some((ending) => name.endsWith(ending)))
      .map(async (name): Promise<SourceFile> => ({ name, text: await readText(path.join(root, name)) })),
  );
  const settingFile = files.find(({ name }) => name === SETTING);
  const settingText = settingFile?.text ?? (await readText(path.join(root, SETTING)));
  const limit = sizeLimitOf(settingText);
  const inSource = files
    .filter(({ name }) => name.startsWith(`${SOURCE}/`))
    .map(({ name, text: body }) => ({ name: name.slice(SOURCE.length + 1), text: body }));
  const { found, source } = checkSource(inSource, readSchemas(inSource));
  return {
    files,
    found: await checkEveryFile({ files, found, limit, names, root, scanned }),
    ...(source === undefined ? {} : { source }),
  };
};

export { isGenerated, readDesign };
