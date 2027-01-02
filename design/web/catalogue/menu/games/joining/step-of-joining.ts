// What each step between Join and the room is given, and what this computer lacks for a game.
import type { ComponentProps } from 'preact';
import type { FilesWindow } from '#parts/widgets/dialogs/files-window/files-window.tsx';
import { mapOfGame } from '#catalogue/menu/games/known-of-game.ts';
import type { OpenGame } from '#catalogue/menu/games/open-games.ts';

interface ToJoin {
  readonly game: OpenGame;
  readonly observing: boolean;
  readonly onClose: () => void;
}

interface StepOfJoining extends ToJoin {
  readonly onNext: () => void;
}

const lackedFor = (game: OpenGame): ComponentProps<typeof FilesWindow>['items'] => [
  ...(game.mapMissing ? [{ kind: 'map' as const, name: mapOfGame(game).name, size: '14 MB' }] : []),
  ...game.mods.map((name) => ({ kind: 'mod' as const, name })),
];

export { lackedFor };
export type { StepOfJoining, ToJoin };
