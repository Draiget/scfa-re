// The checks that stand on every file of the design as a text: its form, its size, its topic and the paths its
// Settings name. They run on the one reading of the folder; a file they refuse is named before any gate builds on it.
import { checkExceptions } from './exceptions.ts';
import { checkFileSizes } from './file-size.ts';
import type { SizeLimit } from './file-size.ts';
import type { SourceFile } from './files.ts';
import { checkForms } from './forms.ts';
import { checkLineLimits } from './line-limits.ts';
import { checkTopics } from './maps.ts';
import { checkConfiguredPaths } from './paths.ts';
import { checkSingleGlobs } from './single-globs.ts';
import { checkFontsIn } from './typeface-files.ts';
import type { Finding } from '#checks/finding.ts';

const OXLINT = 'checks/settings/oxlint.jsonc';

/** A setting file: a JSONC setting, a dotfile, or a file of the lint settings folder. */
const isSetting = ({ name }: SourceFile): boolean =>
  name.endsWith('.jsonc') || name.startsWith('.') || name.startsWith('checks/settings/');

interface EveryFile {
  readonly files: readonly SourceFile[];
  /** What the gates of the source already found; these checks stand beside it, in this order. */
  readonly found: readonly Finding[];
  readonly limit: SizeLimit;
  /** Every name below the design and the pages folder, generated files among them. */
  readonly names: readonly string[];
  readonly root: string;
  readonly scanned: readonly string[];
}

/** Every check over the files as texts, with what the source gates found standing where it stands in the order. */
const checkEveryFile = async ({
  files,
  found,
  limit,
  names,
  root,
  scanned,
}: EveryFile): Promise<readonly Finding[]> => [
  ...checkForms(
    names,
    files.filter(({ name }) => name.endsWith('.html')),
  ),
  ...checkExceptions(files.filter(({ name }) => !name.endsWith('.md'))),
  ...checkFileSizes(files, limit),
  ...checkLineLimits(
    files.filter((file) => file.name.endsWith('rc.jsonc') || isSetting(file)),
    OXLINT,
  ),
  ...found,
  ...checkSingleGlobs(files.filter(({ name }) => name.startsWith('web/') || name.startsWith('preview/'))),
  ...checkTopics(files.filter(({ name }) => !name.endsWith('.md') && !name.startsWith('..'))),
  ...(await checkConfiguredPaths(root, scanned, new Map(files.map(({ name, text }) => [name, text])))),
  ...(await checkFontsIn(root, files)),
];

export { checkEveryFile };
