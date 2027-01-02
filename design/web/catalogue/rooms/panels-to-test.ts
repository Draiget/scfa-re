// Every panel that opens over the room, and a room with one place of each kind for them: what the tests of the panels go through.
import { nothing } from '#catalogue/sample.ts';
import { ME, OTHER } from '#catalogue/who.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { FIRST_PRESETS } from './demo-presets.ts';
import { formOfScreen, roomsOfScreen } from './form-of-screen.ts';
import { moreWays } from './more-ways.ts';
import type { Shown } from './opened-panel.ts';
import type { Given } from './room-panels.tsx';
import type { Seat } from './roster-seats.ts';
import { OPTIONS } from './windows/rules-data.ts';

const COMPUTER = 'AIx: M28 Adaptive';

/** One place of each kind, and as many more as the largest room has. */
const KINDS: readonly Seat[] = [
  { colour: 'blue', faction: 'uef', holder: 'own', kind: 'taken', name: ME, place: 1, rating: 1240, team: 1 },
  {
    colour: 'red',
    faction: 'cybran',
    kind: 'taken',
    name: OTHER,
    ping: 212,
    place: 2,
    rating: 1310,
    relay: true,
    team: 2,
  },
  { colour: 'mint', holder: 'computer', kind: 'taken', name: COMPUTER, place: 3, rating: 1300, team: 2 },
  { kind: 'open', place: 4 },
  { kind: 'closed', place: 5 },
  { kind: 'closed', mex: true, place: 6 },
];
const MOST = 16;
const SEATS: readonly Seat[] = Array.from(
  { length: MOST },
  (_none, index): Seat => KINDS[index] ?? { kind: 'open', place: index + 1 },
);
const TAKEN = [1, 2];

interface Opened {
  readonly ai?: boolean;
  readonly kind: Shown;
  readonly place?: number;
}

/** The panels that open beside the line of a player or the mark of a place. */
const OF_PLACES: readonly Opened[] = [
  ...KINDS.map(({ place }): Opened => ({ kind: 'seat', place })),
  { ai: true, kind: 'seat', place: 3 },
  { ai: true, kind: 'seat', place: 4 },
  ...(['player', 'speed', 'swap', 'kick', 'colour', 'faction', 'team'] as const).flatMap((kind) =>
    TAKEN.map((place): Opened => ({ kind, place })),
  ),
];
const OF_THE_ROOM: readonly Opened[] = (
  [
    'fill',
    'teams',
    'observers',
    'invite',
    'presets',
    'rename-preset',
    'save-preset',
    'leave',
    'look',
    'more',
    'spawn',
  ] as const
).map((kind) => ({ kind }));

const RULES = { onDefaults: nothing, onOption: nothing, options: OPTIONS };
const PRESETS = {
  ...FIRST_PRESETS,
  onChoose: nothing,
  onDuplicate: nothing,
  onRemove: nothing,
  onRename: nothing,
  onSave: nothing,
  onSaveAs: nothing,
  setup: { map: texts['samples/map'], players: 8 },
};

const given = ({ high, wide }: Screen, still: boolean, opened: Opened): Given => ({
  act: nothing,
  auto: 'none',
  fillTeams: 2,
  form: formOfScreen(wide, high),
  observers: [{ name: 'WinoGarcia', rating: 980 }],
  onClose: nothing,
  onLeave: nothing,
  onShow: nothing,
  options: RULES,
  presets: PRESETS,
  seats: SEATS,
  still,
  watching: false,
  ways: moreWays({
    act: nothing,
    form: formOfScreen(wide, high),
    onOpen: nothing,
    rooms: roomsOfScreen(wide, high),
    said: { spawn: 'Optimal balance mirrored (Revealed)' },
    viewer: still ? 'guest' : 'host',
  }),
  ...opened,
});

export { OF_PLACES, OF_THE_ROOM, given };
export type { Opened };
