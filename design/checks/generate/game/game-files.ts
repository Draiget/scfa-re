// The one file of the game. It is committed, as the game is built without Node; its test reads it with the game's own Lua.
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { headOf } from '#checks/generate/generated-file.ts';
import type { GeneratedFile } from '#checks/generate/generated-file.ts';
import { gameData } from './game-data.ts';
import { checksumOf } from './checksum.ts';
import { inLua } from './lua.ts';

const GAME_FOLDER = 'generated/game';
const GAME_FILE = `${GAME_FOLDER}/design.lua`;

const gameFiles = (source: CheckedSource): readonly GeneratedFile[] => {
  const design = gameData(source);
  const whole = { checksum: checksumOf(design), design, source: source.digest };
  return [{ name: GAME_FILE, text: `-- ${headOf(source.digest)}\nreturn ${inLua(whole)}\n` }];
};

export { GAME_FOLDER, GAME_FILE, gameFiles };
