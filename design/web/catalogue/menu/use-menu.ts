// All that the menu of the preview holds while it is shown.
import type { Opening } from '#catalogue/opened.ts';
import { useCorners } from './corners/use-corners.ts';
import type { Corners } from './corners/use-corners.ts';
import { useGames } from './games/use-games.ts';
import type { Games } from './games/use-games.ts';
import { useWindows } from './games/use-windows.ts';
import { useOpened } from './use-opened.ts';
import type { Opened } from './use-opened.ts';

interface Menu {
  readonly corners: Corners;
  readonly games: Games;
  readonly opened: Opened;
  readonly windows: ReturnType<typeof useWindows>;
}

const useMenu = (opening: Opening): Menu => {
  const games = useGames();
  const opened = useOpened(opening);
  return {
    corners: useCorners(opening, opened.open),
    games,
    opened,
    windows: useWindows(opening, games.chosen),
  };
};

export { useMenu };
