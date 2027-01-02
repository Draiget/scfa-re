// What the page of a screen tells the viewer around it. It stands in a frame of its own, so the hands over it are its own; what
// It says is data from another page, and is read as such.
import { watchHands } from './hands.ts';
import type { Turn } from './hands.ts';
import { watchSpace } from './space.ts';

/** Another page that the player went to from this one, such as the room that a game of the list leads to. */
interface Opened {
  readonly options: Readonly<Record<string, string>>;
  readonly path: string;
}

/** `isLeft`: the keyboard has gone from this page. */
type Told =
  { readonly isHeld: boolean } | { readonly isLeft: true } | { readonly opens: Opened } | { readonly turn: Turn };

const isRecord = (value: unknown): value is Readonly<Record<string, unknown>> =>
  typeof value === 'object' && value !== null;

const isPoint = (value: unknown): value is Turn['at'] =>
  isRecord(value) && Number.isFinite(value['across']) && Number.isFinite(value['down']);

const isTurn = (value: unknown): value is Turn =>
  isRecord(value) &&
  isPoint(value['at']) &&
  isPoint(value['moved']) &&
  Number.isFinite(value['by']) &&
  Number(value['by']) > 0;

/** Only words that can stand in an address of the viewer itself: never the address of another place. */
const PATH = /^[a-z0-9-]+(?:\/[a-z0-9-]+)*$/u;

const isOpened = (value: unknown): value is Opened =>
  isRecord(value) &&
  typeof value['path'] === 'string' &&
  PATH.test(value['path']) &&
  isRecord(value['options']) &&
  Object.values(value['options']).every((answer) => typeof answer === 'string');

const toldIn = (data: unknown): Told | undefined => {
  if (!isRecord(data)) {
    return undefined;
  }
  const { isHeld, isLeft, opens, turn } = data;
  if (isOpened(opens)) {
    return { opens };
  }
  if (isTurn(turn)) {
    return { turn };
  }
  if (isLeft === true) {
    return { isLeft };
  }
  return typeof isHeld === 'boolean' ? { isHeld } : undefined;
};

const tell = (told: Told): void => {
  // The page cannot know from where the viewer was opened, and says nothing that is a secret.
  parent.postMessage(told, '*');
};

/** Called where the player goes to another page; the viewer shows it in place of this one. */
const openPage = (path: string, options: Opened['options'] = {}): void => {
  tell({ opens: { options, path } });
};

/** Called once by the page of a screen. */
const tellViewer = (): void => {
  watchHands(document.documentElement, (turn) => {
    tell({ turn });
  });
  watchSpace({
    hold: (isHeld) => {
      tell({ isHeld });
    },
    leave: () => {
      tell({ isLeft: true });
    },
  });
};

export { openPage, tellViewer, toldIn };
export type { Opened, Told };
