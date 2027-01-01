// What the source holds beside the values: the pages, the parts, the words, the signs, the screens and the levels.
import type { LevelDef } from './groups.ts';
import { levelsIn } from './groups.ts';
import type { Icon } from './icons.ts';
import { iconsIn } from './icons.ts';
import type { Page } from './pages.ts';
import { pagesIn } from './pages.ts';
import type { Part } from './parts.ts';
import { partsIn } from './parts.ts';
import type { Definitions } from './definitions.ts';
import type { ScreenInFile } from './screens.ts';
import { screensIn } from './screens.ts';
import type { Document } from './text.ts';
import type { Text } from './texts.ts';
import { textsIn } from './texts.ts';

interface Contents {
  readonly icons: readonly Icon[];
  readonly pages: readonly Page[];
  readonly parts: readonly Part[];
  readonly screens: readonly ScreenInFile[];
  readonly texts: readonly Text[];
  readonly levels: readonly LevelDef[];
}

const contentsOf = (documents: ReadonlyMap<string, Document>, definitions: Definitions): Contents => {
  const icons = iconsIn(documents);
  return {
    icons,
    levels: levelsIn(documents),
    pages: pagesIn(documents),
    parts: partsIn(documents, icons),
    screens: screensIn(documents, definitions),
    texts: textsIn(documents),
  };
};

export { contentsOf };
export type { Contents };
