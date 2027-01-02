// Who sits in the room that the preview shows, and where each of them begins on its map.
import type { Observer } from '#parts/widgets/dialogs/observers-window/observers-window.tsx';
import type { Row } from '#parts/widgets/lists/player-list/player-list.tsx';
import type { Start } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import { ME, OTHER } from '#catalogue/who.ts';
import { mapForPlaces } from './demo-maps.ts';
import type { DemoMap } from './demo-maps.ts';
import type { Page } from './over/use-over-room.ts';
import type { Show } from './room-panels.tsx';
import type { RosterAction, Seat } from './roster-seats.ts';

/** Who looks at the room. */
type Viewer = 'alone' | 'guest' | 'host' | 'observer';

/** How the room is: with players, with nobody but oneself, or with one player whose link is gone. */
type Situation = 'empty' | 'filled' | 'lost-connection';

/** Who has the places of the room, and who looks at them. */
interface Seats {
  readonly places: number;
  readonly situation: Situation;
  readonly viewer: Viewer;
}

/** What the room itself holds and does: the roster, its actions, and how a panel is opened over it. */
interface Own {
  /** Every press in the room is answered by the roster. */
  readonly act: (action: RosterAction) => void;
  /** The place that he took since he came in. */
  readonly at?: number | undefined;
  /** Lines the room itself said in the chat. */
  readonly lines: readonly string[];
  /** The map that is played on. */
  readonly map: DemoMap;
  readonly observers: readonly Observer[];
  /** Opens a page over the room. */
  readonly onOpen: (page: Page) => void;
  readonly onReady: () => void;
  /** Opens a panel over the room, for a place where the panel is about one. */
  readonly onShow: Show;
  /** He asks for a place: a free one is his from then on. */
  readonly onTake: (place: number) => void;
  readonly ready: boolean;
  readonly seats: readonly Seat[];
  readonly watching: boolean;
}

/** Where the player of a place begins, as shares of the map. */
interface Spot {
  readonly x: number;
  readonly y: number;
}

type Place = Row & Spot;

const ONE = 1;
const TWO = 2;
const ai = { holder: 'computer', kind: 'taken', name: texts['samples/computer'], rating: 1300, team: TWO } as const;

/** Whom the player meets in a room of another, and who opened that room. */
const HOST = {
  colour: 'red',
  faction: 'cybran',
  kind: 'taken',
  name: OTHER,
  ping: 38,
  rating: 1310,
  speed: 'fast',
} as const;
/** Where he sits in the own room of the player, and where in his own. */
const HIS_PLACE = { guest: 6, host: 1 } as const;

const PLAYERS: readonly Row[] = [
  { ...ai, colour: 'mint', place: ONE },
  {
    colour: 'blue',
    faction: 'uef',
    holder: 'own',
    host: true,
    kind: 'taken',
    name: ME,
    place: 2,
    rating: 1240,
    speed: 'fast',
    team: ONE,
  },
  { ...ai, colour: 'orange', place: 3 },
  {
    colour: 'yellow',
    faction: 'seraphim',
    kind: 'taken',
    link: 'slow',
    name: 'M3RT1N99',
    ping: 212,
    place: 4,
    rating: 1125,
    relay: true,
    speed: 'dips',
    team: ONE,
  },
  { ...ai, colour: 'violet', place: 5 },
  { ...HOST, place: HIS_PLACE.guest, ready: true, team: ONE },
  { kind: 'open', place: 7 },
  {
    colour: 'green',
    faction: 'aeon',
    kind: 'taken',
    name: 'WinoGarcia',
    ping: 54,
    place: 8,
    rating: 980,
    ready: true,
    speed: 'dips',
    team: ONE,
  },
];

const MORE_COLOURS = ['lime', 'sea', 'pink', 'white', 'navy', 'maroon', 'olive', 'grey'] as const;

/** The places after the eighth are AIs. */
const further = PLAYERS.map(
  (_player, index): Row => ({ ...ai, colour: MORE_COLOURS[index], place: PLAYERS.length + index + 1 }),
);

/** In a room of his own the other player has the first place, and the AI that had it takes the one that he leaves. */
const ofAnother = (one: Row): Row => {
  if (one.place === HIS_PLACE.host) {
    return { ...HOST, host: true, place: one.place, team: TWO };
  }
  return one.place === HIS_PLACE.guest ? { ...ai, colour: 'mint', place: one.place, team: ONE } : one;
};

/** Where a place is on the map: the point of that place in the map's own record, in its order. */
const spotOf = (places: readonly Spot[], index: number): Spot => {
  const spot = places[index];
  if (spot === undefined) {
    throw new TypeError('the map has no such place');
  }
  return spot;
};

/** Everybody else in a skirmish is an AI. */
const seenBy = (viewer: Viewer, one: Place): Place => {
  if (one.kind !== 'taken') {
    return one;
  }
  if (viewer === 'alone') {
    const { place, x, y } = one;
    return one.holder === 'own' ? { ...one, host: false } : { ...ai, colour: one.colour, place, x, y };
  }
  if (viewer === 'host' || one.holder !== 'own') {
    return one;
  }
  // A guest has the same place and colour. Who looks on has no place, and finds both free.
  const { place, x, y } = one;
  return viewer === 'guest' ? { ...one, host: false } : { kind: 'open', place, x, y };
};

/** The player whose link is gone. */
const LOST = 4;

const inSituation = (situation: Situation, one: Place): Place => {
  const { holder, kind, place, x, y } = one;
  if (situation === 'empty' && holder !== 'own') {
    return { kind: 'open', place, x, y };
  }
  return situation === 'lost-connection' && place === LOST && kind === 'taken'
    ? { ...one, link: 'lost', ping: undefined }
    : one;
};

/** The room is that of another player. */
const ofOthers = (viewer: Viewer): boolean => viewer === 'guest' || viewer === 'observer';

/** He has the place that he took, where it was free, and leaves his own free. The points on the map stay where they are. */
const afterMove = (places: readonly Place[], at: number | undefined): readonly Place[] => {
  const from = places.find(({ holder }) => holder === 'own');
  const to = places.find(({ kind, place }) => kind === 'open' && place === at);
  if (from === undefined || to === undefined) {
    return places;
  }
  const spotOfPlace = ({ place, x, y }: Place): Pick<Place, 'place' | 'x' | 'y'> => ({ place, x, y });
  return places.map((one) => {
    if (one === to) {
      return { ...from, ...spotOfPlace(to) };
    }
    return one === from ? { kind: 'open', ...spotOfPlace(from) } : one;
  });
};

const placesFor = ({
  at,
  places,
  ready = false,
  situation,
  viewer,
}: Partial<Pick<Own, 'at' | 'ready'>> & Seats): readonly Place[] => {
  // The map is the nearest one with at least this many places, so every place stands at its own point.
  // A count larger than every map stops at the largest map's places.
  const spots = mapForPlaces(places).places;
  const seated = ofOthers(viewer) ? PLAYERS.map((row) => ofAnother(row)) : PLAYERS;
  const all = [...seated, ...further]
    .slice(0, Math.min(places, spots.length))
    .map((row, index): Place => ({ ...row, ...spotOf(spots, index) }))
    .map((one) => seenBy(viewer, inSituation(situation, one)))
    .map((one) => (one.holder === 'own' ? { ...one, ready } : one));
  return afterMove(all, at);
};

const rowOf = ({ x: _across, y: _down, ...row }: Place): Row => row;

const startOf = ({ colour, faction, kind, name, place, team, x, y }: Place): Start => ({
  kind,
  place,
  x,
  y,
  ...(colour !== undefined && { colour }),
  ...(faction !== undefined && { faction }),
  ...(name !== undefined && { name }),
  ...(team !== undefined && { team: filled(texts['players/team'], { team }) }),
});

export { SAVES_DEMO } from './demo-saves.ts';
export { HOST, ofOthers, placesFor, rowOf, spotOf, startOf };
export type { Own, Seats, Situation, Viewer };
