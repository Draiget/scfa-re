// The preset in use, as the host has it: what changes the room marks it as changed, and it is chosen, saved, named and deleted.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { buttonOf, press } from './over/pressed-in-room.ts';

const PC: Screen = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 };
const FIRST = texts['presets/sample'];
const DUEL = 'Quick duel';
const IN_USE = 'Preset in use: ';
const CHANGED = `, ${texts['presets/changed']}`;
const SAVE = texts['actions/save'];

/** What the button of the presets says: the name, and whether the room was changed since. */
const presetOf = (room: Element): string | undefined => {
  const label = [...room.querySelectorAll('button')]
    .map((button) => button.getAttribute('aria-label') ?? '')
    .find((spoken) => spoken.startsWith(IN_USE));
  return label?.slice(IN_USE.length);
};

const canSave = (room: Element): string =>
  buttonOf(room, SAVE).matches('[disabled], [aria-disabled="true"]') ? 'nothing to save' : 'can be saved';

/** What a preset brings: the map, and how many places there are. */
const setupOf = (room: Element): Readonly<Record<string, unknown>> => ({
  isOnMap: room.textContent.includes("Seton's Clutch"),
  places: room.querySelectorAll('ul > li:has([data-room])').length,
  preset: presetOf(room),
});

const write = async (room: Element, name: string): Promise<void> => {
  const field = room.querySelector<HTMLInputElement>('dialog input');
  if (field === null) {
    throw new TypeError('no name can be written');
  }
  await userEvent.fill(field, name);
};

const windowIn = (room: Element): Element => room.querySelector('dialog') ?? room;

const openPresets = async (room: Element): Promise<void> => {
  await press(room, presetOf(room) === undefined ? texts['presets/title'] : IN_USE);
};

/** What the host sets beside the preset, each from the room as it opens. */
const CHANGES = {
  'a mod': async (room: Element): Promise<void> => {
    await press(room, texts['rules/mods']);
    await press(room, texts['mods/switch-all-off']);
  },
  'a place': async (room: Element): Promise<void> => {
    await press(room, 'Close the place');
  },
  'an option': async (room: Element): Promise<void> => {
    await press(room, texts['rules/game-options']);
    await press(room, texts['rules/defaults']);
  },
};

describe('the preset in use', () => {
  it.each(Object.entries(CHANGES))('is marked as changed by %s, and can be saved then', async (_what, change) => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();

    expect(presetOf(room)).toBe(FIRST);
    expect(canSave(room)).toBe('nothing to save');

    await change(room);

    expect(presetOf(room)).toBe(`${FIRST}${CHANGED}`);
    expect(canSave(room)).toBe('can be saved');
  });

  it('is saved with what was changed', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await press(room, 'Close the place');
    await press(room, SAVE);

    expect(presetOf(room)).toBe(FIRST);
    expect(canSave(room)).toBe('nothing to save');
    expect(room.textContent).toContain(`"${FIRST}" is saved`);
  });

  it('is another one once it is chosen, which closes the presets and says so', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await openPresets(room);
    await press(room, DUEL);

    expect(room.querySelector('dialog')).toBeNull();
    expect(presetOf(room)).toBe(DUEL);
    expect(room.textContent).toContain(`"${DUEL}" is in use`);
  });

  it('brings its map and its places, until that is taken back', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    const before = setupOf(room);
    await openPresets(room);
    await press(room, DUEL);

    expect(setupOf(room)).toStrictEqual({ isOnMap: false, places: 2, preset: DUEL });

    await press(room, texts['actions/undo']);

    expect(setupOf(room)).toStrictEqual(before);
  });

  it('takes the name that the room is saved under, and another one when it is renamed', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await openPresets(room);
    await press(room, texts['presets/save-as-new']);
    await write(room, 'Friday');
    await press(windowIn(room), SAVE);

    expect(presetOf(room)).toBe('Friday');

    await openPresets(room);
    await press(room, texts['save-preset/rename']);
    await write(room, 'Saturday');
    await press(windowIn(room), texts['save-preset/rename']);

    expect(presetOf(room)).toBe('Saturday');
  });

  it('is none once it is deleted, until that is taken back', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await openPresets(room);
    await press(room, texts['load-game/delete']);

    expect(presetOf(room)).toBeUndefined();

    await press(room, texts['actions/undo']);

    expect(presetOf(room)).toBe(FIRST);
  });
});
