// A control whose words depend on what was chosen has one place: with every value that the source names it covers nothing,
// Leaves its block nowhere, and nothing else of the room moves.
import { describe, expect, it } from 'vitest';
import { valuesOf, wordsOf } from '#catalogue/values-of.ts';
import styles from '#parts/screens/scenes/room-page/room-page.module.css';
import { boxOf, isWithin, wordsIn, writtenOverIn } from '#testing/boxes.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { coveringIn, nameOf, piecesIn } from '#testing/pieces.ts';
import type { Said } from './said.ts';
import { roomOn } from './shown-room.ts';

type Chosen = readonly [what: string, said: Partial<Said>];

const LINE = 'components/data-display/player-row';
const HEAD = 'widgets/bars/room-head';
const MAP = 'components/data-display/map-info';
const RULE = 'components/data-display/rule-row';
/** Two digits begin after the ninth. */
const NINE = 9;
const OBSERVERS = [0, NINE, NINE + 1] as const;

const ofEach = (path: string, name: string, said: (value: string) => Partial<Said>): readonly Chosen[] =>
  wordsOf(path, name).map((value) => [`${name} ${value}`, said(value)]);

const ofPlayer = (name: string): readonly Chosen[] =>
  valuesOf(LINE, name).map((value) => [`${name} ${String(value)}`, { player: { [name]: value } }]);

/** Every value of every control of the room that shows one. */
const CHOSEN: readonly Chosen[] = [
  ...ofEach(MAP, 'spawn', (spawn) => ({ spawn })),
  ...ofEach(MAP, 'name', (map) => ({ map })),
  ...ofEach(HEAD, 'title', (title) => ({ title })),
  ...ofEach(HEAD, 'preset', (preset) => ({ preset })),
  ...ofEach(HEAD, 'preset', (preset) => ({ changed: true, preset })),
  ...ofEach(RULE, 'value', (value) => ({ options: { value } })),
  ...ofEach(RULE, 'more', (more) => ({ options: { more, value: more } })),
  ...OBSERVERS.map((observers): Chosen => [`observers ${String(observers)}`, { observers }]),
  ...['name', 'team', 'faction', 'link', 'ping', 'speed', 'rating'].flatMap((name) => ofPlayer(name)),
];

const BLOCKS = ['about', 'head', 'players', 'chat', 'rules', 'foot'].map((name) => `.${styles[name] ?? ''}`).join(', ');
const PICTURE = `.${styles['picture'] ?? ''}`;

/** Every control, hidden ones with their kept room too; the names on the map stand at their places there. */
const controlsIn = (room: Element): readonly Element[] =>
  [...room.querySelectorAll('button, h1, h2')].filter(
    (control) => control.closest(PICTURE) === null && control.checkVisibility(),
  );

const placeOf = (control: Element): string => {
  const { bottom, left, right, top } = boxOf(control);
  return [left, top, right, bottom].map((edge) => Math.round(edge)).join(' ');
};

const placesIn = (room: Element): readonly string[] => controlsIn(room).map((control) => placeOf(control));

const leavesBlock = (piece: Element): boolean => {
  const block = piece.closest(BLOCKS);
  return block !== null && piece.closest('ul') === null && !isWithin(boxOf(piece), boxOf(block));
};

/** What moved, by its name; or that there are more or fewer controls than before. */
const movedIn = (room: Element, before: readonly string[]): readonly string[] => {
  const controls = controlsIn(room);
  return controls.length === before.length
    ? controls.filter((control, index) => placeOf(control) !== before[index]).map((control) => nameOf(control))
    : [`${String(controls.length)} controls, and ${String(before.length)} before`];
};

const faultsIn = (room: Element, before: readonly string[]): readonly string[] => {
  const pieces = piecesIn(room);
  return [
    ...coveringIn(pieces).map((both) => `covers: ${both}`),
    ...writtenOverIn(wordsIn(room)).map((both) => `written over: ${both}`),
    ...pieces.filter((piece) => leavesBlock(piece)).map((piece) => `leaves its block: ${nameOf(piece)}`),
    ...movedIn(room, before).map((name) => `moved: ${name}`),
  ];
};

describe.each(SCREENS)('what was chosen in the room on $name, $wide x $high', (glass) => {
  it.each(['host', 'guest'] as const)('moves and covers nothing, whatever it is: %s', async (viewer) => {
    expect.hasAssertions();

    const show = await roomOn(glass);
    const before = placesIn(show({ viewer }));
    const faults = CHOSEN.flatMap(([what, said]) =>
      faultsIn(show({ said, viewer }), before).map((fault) => `${what} ${fault}`),
    );

    expect(before.length).toBeGreaterThan(0);
    expect(faults).toStrictEqual([]);
  });
});
