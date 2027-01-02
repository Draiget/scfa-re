// The places of the roster as data: a seat of the list, and what filling or shutting mex did to it.
// The actions on them stand in roster-places.ts and roster-teams.ts. The reducer is in roster.ts.
import type { Observer } from '#parts/widgets/dialogs/observers-window/observers-window.tsx';
import type { KeptGame } from '#parts/widgets/dialogs/load-game/load-game.tsx';
import type { Row } from '#parts/widgets/lists/player-list/player-list.tsx';
import { choices } from '#parts/foundations/tokens/tokens.ts';
import { ME } from '#catalogue/who.ts';
import type { DemoPreset } from './demo-presets.ts';

type ColourName = NonNullable<Row['colour']>;
type FactionName = NonNullable<Row['faction']>;

/** One place of the room: a row of the list, and what filling or shutting mex did to it. */
interface Seat extends Row {
  /** An AI that filling the open places put here, so the teams window can take it away again. */
  readonly filled?: boolean;
  /** A closed place whose mass points stay for the others. */
  readonly mex?: boolean;
}

interface Notice {
  readonly text: string;
  readonly undo: boolean;
}

interface PresetsInUse {
  readonly changed: boolean;
  /** Without it no preset is in use. */
  readonly inUse?: string | undefined;
  readonly kept: readonly DemoPreset[];
}

interface Roster {
  readonly auto: string;
  readonly before?: readonly Seat[] | undefined;
  readonly fillTeams: number;
  readonly left?: Seat | undefined;
  readonly lines: readonly string[];
  /** The map before the last preset was put in use, so that undoing brings it back. */
  readonly mapBefore?: string | undefined;
  readonly notice?: Notice | undefined;
  readonly observers: readonly Observer[];
  /** The kept presets, the name of the one in use, and whether the room was changed since. */
  readonly presets: PresetsInUse;
  /** The presets before the press that the notice can take back. */
  readonly presetsBefore?: PresetsInUse | undefined;
  /** The games that were kept, newest first, that the page of loading shows. */
  readonly saves: readonly KeptGame[];
  /** The kept games before the last one was thrown away, so the notice can give it back. */
  readonly savesBefore?: readonly KeptGame[] | undefined;
  readonly seats: readonly Seat[];
  readonly watching: boolean;
}

type RosterAction =
  | { readonly colour: ColourName; readonly kind: 'colour'; readonly place: number }
  | { readonly faction: FactionName | undefined; readonly kind: 'faction'; readonly place: number }
  | { readonly kind: 'team'; readonly place: number; readonly team: number }
  | { readonly kind: 'ai'; readonly name: string; readonly place: number }
  | { readonly kind: 'fill'; readonly name: string }
  | { readonly kind: 'remove-ai'; readonly place: number }
  | { readonly kind: 'kick'; readonly place: number }
  | { readonly kind: 'close'; readonly mex: boolean; readonly place: number }
  | { readonly kind: 'open-place'; readonly place: number }
  | { readonly kind: 'take'; readonly place: number }
  | { readonly kind: 'move'; readonly from: number; readonly to: number }
  | { readonly kind: 'swap'; readonly one: number; readonly two: number }
  | { readonly kind: 'balance' }
  | { readonly kind: 'all-places' }
  | { readonly kind: 'unfill' }
  | { readonly kind: 'auto'; readonly value: string }
  | { readonly kind: 'fill-teams'; readonly value: number }
  | { readonly kind: 'observe' }
  | { readonly kind: 'ready' }
  | { readonly kind: 'move-observers'; readonly place: number }
  | { readonly kind: 'remove-observer'; readonly name: string }
  | { readonly kind: 'map'; readonly places: number }
  | { readonly kind: 'say'; readonly text: string }
  | { readonly kind: 'load-save'; readonly name: string }
  | { readonly kind: 'delete-save'; readonly name: string }
  | {
      readonly kind: 'preset';
      /** The map until now. */
      readonly map: string;
      readonly name: string;
      readonly seats: readonly Seat[];
      /** The map of the preset. */
      readonly to: string;
    }
  | { readonly kind: 'delete-preset' }
  | { readonly kind: 'duplicate-preset' }
  | { readonly kind: 'rename-preset'; readonly name: string }
  | { readonly kind: 'save-preset'; readonly setup: Omit<DemoPreset, 'name'> }
  | { readonly kind: 'save-preset-as'; readonly preset: DemoPreset }
  | { readonly kind: 'touch' }
  | { readonly kind: 'undo' }
  | { readonly kind: 'dismiss-notice' };

const DEMO_OBSERVERS: readonly Observer[] = [
  { cpu: 131, name: 'Saltwind', ping: 62, rating: 1480 },
  { cpu: 188, name: 'oldtimer_44', ping: 118, rating: 720 },
];

const NO_PRESETS: PresetsInUse = { changed: false, kept: [] };

/** The room the preview shows, before anything is pressed in it. */
const initialRoster = (rows: readonly Row[], watching: boolean, saves: readonly KeptGame[] = []): Roster => ({
  auto: 'off',
  fillTeams: 2,
  lines: [],
  observers: DEMO_OBSERVERS,
  presets: NO_PRESETS,
  saves,
  seats: rows.map((row) => ({ ...row })),
  watching,
});

/** What an AI is rated, by its kind and maker: an AIx over a plain AI, an M28 over both. */
const AI_X_RATING = 400;
const M28_RATING = 900;
const AI_RATING = 300;

/** How strong an AI is rated, as the game rates the AIs by name. */
const ratingOfAi = (name: string): number =>
  AI_RATING + (name.startsWith('AIx') ? AI_X_RATING : 0) + (name.includes('M28') ? M28_RATING : 0);
const ratingOf = (seat: Seat): number => seat.rating ?? (seat.name === undefined ? 0 : ratingOfAi(seat.name));
const freeColourOf = (seats: readonly Seat[]): ColourName => {
  const used = new Set(seats.filter(({ kind }) => kind === 'taken').map(({ colour }) => colour));
  return choices.player.find((colour) => !used.has(colour)) ?? 'white';
};

/** The rating of the player at this computer while he has no place to read it from. */
const OWN_RATING = 1240;

/** The player at this computer, when he takes a place without having had one. */
const ownSeat = (colour: ColourName, place: number): Seat => ({
  colour,
  faction: 'uef',
  holder: 'own',
  kind: 'taken',
  name: ME,
  place,
  rating: OWN_RATING,
  speed: 'fast',
  team: 1,
});

interface AiSeat {
  readonly colour: ColourName;
  readonly filled: boolean;
  readonly name: string;
  readonly place: number;
  readonly team: number;
}

/** An AI in a place, as adding or filling puts it there. */
const aiSeat = ({ colour, filled, name, place, team }: AiSeat): Seat => ({
  colour,
  holder: 'computer',
  kind: 'taken',
  name,
  place,
  rating: ratingOfAi(name),
  team,
  ...(filled && { filled: true }),
});

const openSeat = (place: number): Seat => ({ kind: 'open', place });
const seatAt = (state: Roster, place: number): Seat | undefined => state.seats.find((seat) => seat.place === place);
const at = (state: Roster, place: number, seat: Seat): Roster => ({
  ...state,
  seats: state.seats.map((one) => (one.place === place ? seat : one)),
});
/** One taken place changed by a function, while the function answers a change; otherwise the roster stands. */
const changed = (state: Roster, place: number, change: (seat: Seat) => Seat | undefined): Roster => {
  const seat = seatAt(state, place);
  const next = seat?.kind === 'taken' ? change(seat) : undefined;
  return next === undefined ? state : at(state, place, next);
};
const remembered = (state: Roster, seats: readonly Seat[], text: string): Roster => ({
  ...state,
  before: state.seats,
  notice: { text, undo: true },
  seats,
});
const ownOf = (state: Roster): Seat | undefined =>
  state.seats.find(({ holder, kind }) => holder === 'own' && kind === 'taken');

/** The player at this computer among those who only look on, while he does. */
const watcherOf = (state: Roster): Observer | undefined =>
  state.watching
    ? { me: true, name: ME, rating: state.seats.find(({ holder }) => holder === 'own')?.rating ?? OWN_RATING }
    : undefined;

export {
  aiSeat,
  at,
  changed,
  freeColourOf,
  initialRoster,
  openSeat,
  ownOf,
  ownSeat,
  ratingOf,
  ratingOfAi,
  remembered,
  seatAt,
  watcherOf,
};
export type { Roster, RosterAction, Seat };
