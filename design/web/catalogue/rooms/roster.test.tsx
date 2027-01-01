// The roster of the demo room: every press on a place or on the whole room, answered by the reducer alone.
import { describe, expect, it } from 'vitest';
import type { Row } from '#parts/widgets/lists/player-list/player-list.tsx';
import { initialRoster, rosterReducer } from './roster.ts';
import type { Roster, RosterAction, Seat } from './roster.ts';

/** The places of the room the tests show, in their order. */
const OWN_PLACE = 1;
const OTHER_PLACE = 2;
const AI_PLACE = 3;
const OPEN_PLACE = 4;
const SHUT_PLACE = 5;
const LAST_PLACE = 6;

const ai: Row = {
  colour: 'orange',
  holder: 'computer',
  kind: 'taken',
  name: 'AI: Easy',
  place: AI_PLACE,
  rating: 300,
  team: 2,
};
const ROWS: readonly Row[] = [
  {
    colour: 'blue',
    faction: 'uef',
    holder: 'own',
    kind: 'taken',
    name: 'Draiget',
    place: OWN_PLACE,
    rating: 1240,
    speed: 'fast',
    team: 1,
  },
  {
    colour: 'yellow',
    faction: 'seraphim',
    holder: 'other',
    kind: 'taken',
    name: 'M3RT1N99',
    ping: 212,
    place: OTHER_PLACE,
    rating: 1125,
    team: 1,
  },
  ai,
  { kind: 'open', place: OPEN_PLACE },
  { kind: 'closed', place: SHUT_PLACE },
  {
    colour: 'green',
    faction: 'aeon',
    holder: 'other',
    kind: 'taken',
    name: 'WinoGarcia',
    place: LAST_PLACE,
    rating: 980,
    team: 1,
  },
];

const FULL_ROWS: readonly Row[] = ROWS.filter(({ kind }) => kind === 'taken');

const start = (watching = false): Roster => initialRoster(ROWS, watching);
const after = (action: RosterAction, from: Roster = start()): Roster => rosterReducer(from, action);
const seatOf = (roster: Roster, place: number): Seat => {
  const seat = roster.seats.find((one) => one.place === place);
  if (seat === undefined) {
    throw new TypeError(`no place ${String(place)}`);
  }
  return seat;
};

describe('one place', () => {
  it('takes an open place and leaves the former one open', () => {
    const roster = after({ kind: 'take', place: OPEN_PLACE });

    expect(seatOf(roster, OPEN_PLACE)).toMatchObject({ holder: 'own', name: 'Draiget' });

    expect(seatOf(roster, OWN_PLACE).kind).toBe('open');
  });

  it('refuses a taken place, and gives a place to one who only looks on', () => {
    const before = start();

    expect(after({ kind: 'take', place: OTHER_PLACE }, before)).toBe(before);

    const watching = initialRoster([{ kind: 'open', place: OWN_PLACE }], true);

    expect(seatOf(after({ kind: 'take', place: OWN_PLACE }, watching), OWN_PLACE)).toMatchObject({
      holder: 'own',
      name: 'Draiget',
    });
  });

  it('changes colour, faction and team, and refuses a colour another has', () => {
    const roster = after({ colour: 'red', kind: 'colour', place: OTHER_PLACE });

    expect(seatOf(roster, OTHER_PLACE).colour).toBe('red');

    expect(after({ colour: 'blue', kind: 'colour', place: OTHER_PLACE }, roster)).toBe(roster);

    const changed = after(
      { kind: 'team', place: OTHER_PLACE, team: 2 },
      after({ faction: 'cybran', kind: 'faction', place: OTHER_PLACE }, roster),
    );

    expect(seatOf(changed, OTHER_PLACE)).toMatchObject({ faction: 'cybran', team: 2 });
  });

  it('puts an AI in an open place and renames an AI', () => {
    const roster = after({ kind: 'ai', name: 'AI: M28 Land', place: OPEN_PLACE });

    expect(seatOf(roster, OPEN_PLACE)).toMatchObject({ holder: 'computer', name: 'AI: M28 Land', rating: 1200 });

    expect(seatOf(after({ kind: 'ai', name: 'AIx: Rush', place: AI_PLACE }, roster), AI_PLACE)).toMatchObject({
      name: 'AIx: Rush',
      rating: 700,
    });
  });

  it('shuts a place with its mass points, and opens it again', () => {
    const shut = after({ kind: 'close', mex: true, place: OPEN_PLACE });

    expect(seatOf(shut, OPEN_PLACE)).toMatchObject({ kind: 'closed', mex: true });

    expect(seatOf(after({ kind: 'open-place', place: OPEN_PLACE }, shut), OPEN_PLACE).kind).toBe('open');
  });

  it('moves to an open place and swaps two taken places', () => {
    const moved = after({ from: OTHER_PLACE, kind: 'move', to: OPEN_PLACE });

    expect(seatOf(moved, OPEN_PLACE).name).toBe('M3RT1N99');

    expect(seatOf(moved, OTHER_PLACE).kind).toBe('open');

    const swapped = after({ kind: 'swap', one: OTHER_PLACE, two: AI_PLACE });

    expect(seatOf(swapped, OTHER_PLACE).name).toBe('AI: Easy');

    expect(seatOf(swapped, AI_PLACE).name).toBe('M3RT1N99');
  });

  it('says ready and takes it back', async () => {
    expect.hasAssertions();

    const ready = after({ kind: 'ready' });

    await expect.poll(() => seatOf(ready, OWN_PLACE).ready).toBeTruthy();

    await expect.poll(() => seatOf(after({ kind: 'ready' }, ready), OWN_PLACE).ready).toBeFalsy();
  });
});

describe('away from a place', () => {
  it('removes an AI at once and gives it back on undo, with no line in the chat', () => {
    const removed = after({ kind: 'remove-ai', place: AI_PLACE });

    expect(seatOf(removed, AI_PLACE).kind).toBe('open');

    expect(removed.lines).toStrictEqual([]);

    expect(seatOf(after({ kind: 'undo' }, removed), AI_PLACE).name).toBe('AI: Easy');
  });

  it('removes a person, writes it in the chat, and gives no undo', async () => {
    expect.hasAssertions();

    const removed = after({ kind: 'kick', place: OTHER_PLACE });

    expect(seatOf(removed, OTHER_PLACE).kind).toBe('open');

    expect(removed.lines).toStrictEqual(['M3RT1N99 was removed from the room']);

    await expect.poll(() => removed.notice?.undo).toBeFalsy();

    expect(seatOf(after({ kind: 'undo' }, removed), OTHER_PLACE).kind).toBe('open');
  });

  it('moves a person to the observers and sends an observer away', () => {
    const moved = after({ kind: 'move-observers', place: OTHER_PLACE });

    expect(seatOf(moved, OTHER_PLACE).kind).toBe('open');

    expect(moved.observers.map(({ name }) => name)).toContain('M3RT1N99');

    expect(after({ kind: 'remove-observer', name: 'Saltwind' }, moved).observers.map(({ name }) => name)).not.toContain(
      'Saltwind',
    );
  });
});

describe('the whole room', () => {
  it('fills only the open places and gives them back on undo', async () => {
    expect.hasAssertions();

    const filled = after({ kind: 'fill', name: 'AI: Easy' });

    expect(seatOf(filled, OPEN_PLACE)).toMatchObject({ filled: true, holder: 'computer' });

    expect(seatOf(filled, SHUT_PLACE).kind).toBe('closed');

    await expect.poll(() => filled.notice?.undo).toBeTruthy();

    expect(seatOf(after({ kind: 'undo' }, filled), OPEN_PLACE).kind).toBe('open');
  });

  it('balances the teams by rating', () => {
    const balanced = after({ kind: 'balance' });

    expect(seatOf(balanced, OWN_PLACE).team).toBe(1);

    expect(seatOf(balanced, AI_PLACE).team).toBe(1);

    expect(seatOf(balanced, OTHER_PLACE).team).toBe(2);

    expect(seatOf(balanced, LAST_PLACE).team).toBe(2);
  });

  it('opens every shut place, shuts every open one, and takes the filled AIs away', () => {
    const opened = after({ kind: 'all-places' });

    expect(seatOf(opened, SHUT_PLACE).kind).toBe('open');

    expect(seatOf(after({ kind: 'all-places' }, opened), OPEN_PLACE).kind).toBe('closed');

    const filled = after({ kind: 'fill', name: 'AI: Easy' });

    expect(seatOf(after({ kind: 'unfill' }, filled), OPEN_PLACE).kind).toBe('open');
  });
});

describe('observing', () => {
  it('leaves the own place and comes back to it, no longer ready', async () => {
    expect.hasAssertions();

    const watching = after({ kind: 'observe' }, after({ kind: 'ready' }));

    expect(seatOf(watching, OWN_PLACE).kind).toBe('open');

    await expect.poll(() => watching.watching).toBeTruthy();

    const back = after({ kind: 'observe' }, watching);

    expect(seatOf(back, OWN_PLACE)).toMatchObject({ holder: 'own', name: 'Draiget', ready: false });

    await expect.poll(() => back.watching).toBeFalsy();
  });

  it('says so when no place is open to come back to', async () => {
    expect.hasAssertions();

    const full = initialRoster(FULL_ROWS, true);

    const stuck = after({ kind: 'observe' }, full);

    await expect.poll(() => stuck.watching).toBeTruthy();

    expect(stuck.notice?.text).toContain('No place is open');
  });
});
