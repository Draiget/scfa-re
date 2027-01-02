// The whole check of the design in its order, and what is written from the source. The program is command.ts.
import type { SourceFile } from './files/files.ts';
import { mapFiles } from './files/maps.ts';
import type { Finding } from './finding.ts';
import { GAME_FOLDER, gameFiles } from './generate/game/game-files.ts';
import type { CheckedSource } from './source/checked-source.ts';
import { extraFiles, removeOthers, staleFiles, trackedStale, writeGenerated } from './generate/generated-file.ts';
import type { GeneratedFile } from './generate/generated-file.ts';
import { FOLDER, webFiles } from './generate/web/web-files.ts';
import { readDesign } from './read-design.ts';
import { checkUses } from './source/uses.ts';
import { SHEETS, checkPartSheets, takenBySheets } from './styles/part-sheets.ts';
import { checkRepeating, stillTimesOf } from './styles/repeating.ts';
import { tokenTypesOf } from './styles/token-types.ts';
import { checkStyles } from './styles/values.ts';

/** The web: the elements and the catalogue that shows them. The preview has a look of its own. */
const WEB = 'web/';

/** The folders that only a generator writes into, so that nothing else may stand there. */
const GENERATED_FOLDERS = [GAME_FOLDER, FOLDER];

/** One that lies in the repository for whoever has no Node: the maps, and the game's file. */
interface Written {
  readonly kept: readonly GeneratedFile[];
  /** Made anew on each computer. */
  readonly made: readonly GeneratedFile[];
}

const writtenFrom = async (source: CheckedSource, files: readonly SourceFile[]): Promise<Written> => ({
  kept: [...mapFiles(files.filter(({ name }) => !name.endsWith('.md'))), ...gameFiles(source)],
  made: await webFiles(source),
});

interface Judged {
  readonly found: readonly Finding[];
  /** Missing when something is refused, so that nothing is written from it. */
  readonly written?: Written;
}

const judge = async (root: string): Promise<Judged> => {
  const { files, found, source } = await readDesign(root);
  if (source === undefined) {
    return { found };
  }
  const sheets = files.filter(({ name }) => name.startsWith(WEB) && name.endsWith('.css'));
  // The catalogue's own sheets style the viewer, not the parts; only the parts' sheets take tokens for them.
  const inKit = sheets.filter(({ name }) => name.startsWith(SHEETS) && !name.startsWith('web/catalogue/'));
  // Without `web/` the game's file is still made from the source alone: no web check is asked of a tree that has none.
  const hasWeb = files.some(({ name }) => name.startsWith(WEB));
  const all = hasWeb
    ? [
        ...found,
        ...checkStyles(sheets, tokenTypesOf(source)),
        ...checkRepeating(sheets, stillTimesOf(source)),
        ...checkPartSheets(
          source.parts,
          inKit,
          files.filter(({ name }) => name.startsWith(SHEETS) && (name.endsWith('.tsx') || name.endsWith('.ts'))),
        ),
        ...checkUses(source, takenBySheets(inKit), files),
      ]
    : [...found];
  return all.length > 0 ? { found: all } : { found: all, written: await writtenFrom(source, files) };
};

/** The web's files are made on each computer; nothing stays there of a part that is gone. */
const writeMade = async (root: string, made: readonly GeneratedFile[]): Promise<void> => {
  await writeGenerated(root, made);
  await removeOthers(root, FOLDER, made);
};

/** Writes the web's files, refuses what else stands in the generated folders, and compares those that lie in the repository. */
const checkDesign = async (root: string): Promise<readonly Finding[]> => {
  const { found, written } = await judge(root);
  if (written === undefined) {
    return found;
  }
  const extras = await extraFiles(root, GENERATED_FOLDERS, [...written.kept, ...written.made]);
  const tracked = await trackedStale(root, written.made);
  if (tracked.length > 0) {
    return [...extras, ...tracked, ...(await staleFiles(root, written.kept))];
  }
  await writeMade(root, written.made);
  return [...extras, ...(await staleFiles(root, written.kept))];
};

const generateDesign = async (root: string): Promise<readonly Finding[]> => {
  const { found, written } = await judge(root);
  if (written !== undefined) {
    await writeGenerated(root, written.kept);
    await removeOthers(root, GAME_FOLDER, written.kept);
    await writeMade(root, written.made);
  }
  return found;
};

export { checkDesign, generateDesign };
