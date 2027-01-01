// Why the game of the preview's room cannot start yet, for whoever looks at it. The gravest reason is said first.
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import type { Row } from '#parts/widgets/lists/player-list/player-list.tsx';
import { HOST, ofOthers } from './demo-players.ts';
import type { Viewer } from './demo-players.ts';

/** A game needs somebody to play against. */
const LEAST = 2;

/** Nothing when the player himself can start the game. */
const reasonToWait = (viewer: Viewer, seats: readonly Row[]): string | undefined => {
  const taken = seats.filter(({ kind }) => kind === 'taken');
  const lost = taken.find(({ link }) => link === 'lost');
  if (lost !== undefined && !ofOthers(viewer)) {
    return filled(texts['room/not-linked'], { name: lost.name ?? '' });
  }
  if (taken.length < LEAST) {
    return texts['room/no-opponent'];
  }
  if (viewer === 'alone') {
    return undefined;
  }
  const waiting = taken.filter(({ holder, ready }) => holder !== 'computer' && ready !== true);
  if (waiting.some(({ holder }) => holder === 'own')) {
    return texts['room/not-ready-yet'];
  }
  const [late] = waiting;
  if (late !== undefined) {
    return filled(texts['room/waiting-for'], { name: late.name ?? '' });
  }
  return ofOthers(viewer) ? filled(texts['room/starts-the-game'], { name: HOST.name }) : undefined;
};

export { reasonToWait };
