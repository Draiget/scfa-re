// The screens of a design as a tree: each below the one that opens it. Windows lie over their screen and need less room.
// How far each screen and window has come is worked out here from its file, the parts in the kit and its windows: a
// Window works when its part stands in the kit and its file names nothing missing, for the demo that opens it is the
// One thing no file shows, so the words of what is missing stand in the file of the screen itself.
import type { ShownScreen } from '#preview/design.ts';
import { WINDOW } from '#preview/list/entries.ts';

interface Place {
  /** The screens that it leads to, each with its own. */
  readonly leads: readonly Place[];
  readonly screen: ShownScreen;
  /** What opens over it, and over that in turn, in the order of the source. */
  readonly windows: readonly ShownScreen[];
}

const mapOf = (screens: readonly ShownScreen[]): readonly Place[] => {
  const below = Map.groupBy(screens, ({ from }) => from);
  const from = ({ id }: ShownScreen): readonly ShownScreen[] => below.get(id) ?? [];
  const over = (screen: ShownScreen): readonly ShownScreen[] =>
    from(screen)
      .filter(({ kind }) => kind === WINDOW)
      .flatMap((one) => [one, ...over(one)]);
  const placeOf = (screen: ShownScreen): Place => {
    const windows = over(screen);
    const isOver = new Set(windows);
    const next = [screen, ...windows].flatMap((one) => from(one)).filter((one) => !isOver.has(one));
    return { leads: next.map((one) => placeOf(one)), screen, windows };
  };
  return screens.filter((one) => one.from === undefined).map((one) => placeOf(one));
};

/** How far a screen or a window has come. */
type MapState = 'Done' | 'Partly' | 'Not yet';

const MAP_STATES: readonly MapState[] = ['Done', 'Partly', 'Not yet'];

/** Every state together, as the filter of the map picks it. */
const ALL = 'All';

interface Coverage {
  /** How many of its things work. */
  readonly done: number;
  /** Its count in words, such as `3 of 9`. */
  readonly label: string;
  /** What is missing, in short lines. */
  readonly missing: readonly string[];
  readonly state: MapState;
  /** How many things it has. */
  readonly total: number;
}

/** A screen as its file in the source gives it, with the words of what is missing. */
interface WithMissing extends ShownScreen {
  readonly missing?: readonly string[] | undefined;
}

const missingOf = (screen: ShownScreen): readonly string[] => (screen as WithMissing).missing ?? [];

const NOT_DRAWN = 'Not shown on a screen yet';
const NOT_DECIDED = 'Its look is not decided yet';
const NO_PART = 'No part draws it yet';

const withReasons = (own: readonly string[], reasons: readonly string[]): readonly string[] => [
  ...own,
  ...reasons.filter((reason) => !own.includes(reason)),
];

const stateFor = (done: number, total: number): MapState => {
  if (done === total) {
    return 'Done';
  }
  return done === 0 ? 'Not yet' : 'Partly';
};

/** A window has two things: its part in the kit, and a demo that opens it. The second stands in its file by its absence. */
const windowCoverage = (screen: ShownScreen, partIds: ReadonlySet<string>): Coverage => {
  const own = missingOf(screen);
  const absent = screen.parts.find((part) => !partIds.has(part));
  const hasPart = screen.parts.length > 0 && absent === undefined;
  const reasons = [
    ...(screen.designed === false ? [NOT_DECIDED] : []),
    ...(screen.parts.length === 0 ? [NO_PART] : []),
    ...(absent === undefined ? [] : [`Its part ${absent} is not in the kit yet`]),
  ];
  const done = (hasPart ? 1 : 0) + (hasPart && own.length === 0 && screen.designed !== false ? 1 : 0);
  const state = stateFor(done, 2);
  return {
    done,
    label: state === 'Done' ? 'Done' : `${done} of 2`,
    missing: withReasons(own, reasons),
    state,
    total: 2,
  };
};

/** A screen has itself, its windows, and one thing for each of its own missing words; it is done only when all work. */
const screenCoverage = (
  screen: ShownScreen,
  windows: readonly ShownScreen[],
  partIds: ReadonlySet<string>,
): Coverage => {
  const own = missingOf(screen);
  const covers = windows.map((one) => windowCoverage(one, partIds));
  const working = covers.filter(({ state }) => state === 'Done').length;
  const done = (screen.isDrawn ? 1 : 0) + working;
  const total = 1 + windows.length + own.length;
  const state = stateFor(done, total);
  const reasons = [...(screen.isDrawn ? [] : [NOT_DRAWN]), ...(screen.designed === false ? [NOT_DECIDED] : [])];
  const windowLines = windows.flatMap((one, index) => {
    const cover = covers[index];
    return cover === undefined || cover.state === 'Done' ? [] : [`${one.name}: ${cover.missing[0] ?? 'not done yet'}`];
  });
  return { done, label: `${done} of ${total}`, missing: withReasons(own, [...reasons, ...windowLines]), state, total };
};

const screensUnder = (place: Place): readonly Place[] => [
  ...(place.screen.kind === 'screen' ? [place] : []),
  ...place.leads.flatMap((one) => screensUnder(one)),
];

/** A section only gathers screens, so it has come as far as they have. */
const sectionCoverage = (place: Place, partIds: ReadonlySet<string>): Coverage => {
  const under = screensUnder(place);
  const covers = under.map(({ screen, windows }) => screenCoverage(screen, windows, partIds));
  const done = covers.filter(({ state }) => state === 'Done').length;
  let state: MapState = 'Partly';
  if (under.length === 0 || covers.every(({ state: one }) => one === 'Not yet')) {
    state = 'Not yet';
  } else if (done === under.length) {
    state = 'Done';
  }
  const missing = under.flatMap(({ screen }, index) => {
    const cover = covers[index];
    return cover === undefined || cover.state === 'Done' ? [] : [`${screen.name}: ${cover.state}`];
  });
  return { done, label: `${done} of ${under.length}`, missing, state, total: under.length };
};

interface Totals {
  readonly all: Readonly<Record<MapState, number>>;
  readonly screens: Readonly<Record<MapState, number>>;
  readonly windows: Readonly<Record<MapState, number>>;
}

const emptyCounts = (): Record<MapState, number> => ({ Done: 0, 'Not yet': 0, Partly: 0 });

/** How many screens and windows stand in each state, over the whole tree. */
const totalsOf = (places: readonly Place[], partIds: ReadonlySet<string>): Totals => {
  const screens = emptyCounts();
  const windows = emptyCounts();
  const visit = (place: Place): void => {
    if (place.screen.kind === 'screen') {
      screens[screenCoverage(place.screen, place.windows, partIds).state] += 1;
    }
    for (const one of place.windows) {
      windows[windowCoverage(one, partIds).state] += 1;
    }
    for (const one of place.leads) {
      visit(one);
    }
  };
  for (const one of places) {
    visit(one);
  }
  const all = emptyCounts();
  for (const state of MAP_STATES) {
    all[state] = screens[state] + windows[state];
  }
  return { all, screens, windows };
};

export { ALL, MAP_STATES, mapOf, screenCoverage, sectionCoverage, totalsOf, windowCoverage };
export type { Coverage, MapState, Place, Totals };
