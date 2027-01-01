// The screens on which the design is looked at: their facts for the preview, and the size of each for its style sheets.
import type { ScreenInFile } from '#checks/source/screens.ts';

const screenFacts = (screens: readonly ScreenInFile[]): string => {
  const facts = screens.map(({ isReckoned: _how, keys: _place, ...says }) => says);
  return `export const screens = ${JSON.stringify(facts, undefined, 2)} as const;\n`;
};

/** An element with the name of a screen has the size of it, in units and as plain numbers. */
const screenSheet = (screens: readonly ScreenInFile[]): string =>
  screens
    .map(
      ({ across, down, id }) =>
        `[data-screen="${id}"] {\n  --screen-across: ${String(across)};\n  --screen-down: ${String(down)};\n}\n`,
    )
    .join('\n');

export { screenFacts, screenSheet };
