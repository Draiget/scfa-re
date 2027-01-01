// The pages over the room: each opens from its row as large as the screen, moves nothing under it, goes back by Back and by Escape,
// And what is chosen in it is said by the room.
import { describe, expect, it, vi } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { buttonOf, press } from './pressed-in-room.ts';
import { needed } from '#catalogue/rooms/shown-map.ts';

const PC: Screen = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 };
const OPTIONS = texts['rules/game-options'];
const VICTORY = 'Victory Condition';

const ROWS = [OPTIONS];

const pageOf = (room: Element): Element | null => room.querySelector('section[data-closes]');

const WAYS = {
  Back: async (room: Element): Promise<void> => {
    await press(room, texts['actions/back']);
  },
  Escape: async (): Promise<void> => {
    await userEvent.keyboard('{Escape}');
  },
};
const WAYS_FROM = ROWS.flatMap((row) => Object.entries(WAYS).map(([name, goBack]) => ({ goBack, name, row })));

const boxOfText = (element: Element): string => JSON.stringify(element.getBoundingClientRect());

/** Where the blocks of the room stand. */
const blocksIn = (room: Element): readonly string[] =>
  [...room.querySelectorAll('main h1, main h2, main button')]
    .filter((one) => one.closest('[data-closes]') === null)
    .map((one) => boxOfText(one));

describe('a page over the room', () => {
  it.each(ROWS)('opens from the row %s as large as the screen, and nothing under it moves', async (row) => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    // The letters come only once the room asks for them.
    await document.fonts.ready;
    const before = blocksIn(room);
    await press(room, row);

    const opened = room.querySelector(`section[aria-label="${row}"]`);

    expect(opened).not.toBeNull();
    expect(JSON.stringify(opened?.getBoundingClientRect())).toBe(
      JSON.stringify(new DOMRect(0, 0, innerWidth, innerHeight)),
    );
    expect(blocksIn(room)).toStrictEqual(before);
  });

  it.each(WAYS_FROM)('goes back to the row $row by $name, and so do the keys', async ({ goBack, row }) => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await press(room, row);
    await goBack(room);
    await vi.waitFor(() => {
      expect(pageOf(room)).toBeNull();
      expect(document.activeElement).toBe(buttonOf(room, row));
    });
  });
});

describe('the game options', () => {
  it('set a value from its list, and the row counts it until all go back to their defaults', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    const row = buttonOf(room, OPTIONS);
    await press(room, OPTIONS);
    await press(room, VICTORY);
    await press(room, 'Supremacy');

    expect(room.querySelector('[role="listbox"]')).toBeNull();
    expect(row.textContent).toMatch(/4 changed.*Supremacy/u);

    await press(room, texts['rules/defaults']);

    expect(row.textContent).not.toContain('changed');
  });

  it('are searched in every group at once, and a chosen group empties the search', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await press(room, OPTIONS);
    const search = needed(pageOf(room)?.querySelector('input'), 'field of the search');
    const groups = (): readonly string[] =>
      [...room.querySelectorAll(`fieldset[aria-label="${OPTIONS}"] [aria-pressed="true"]`)].map(
        (one) => one.textContent,
      );
    const [first] = groups();
    await userEvent.fill(search, 'zzz');

    expect(pageOf(room)?.textContent).toContain(texts['rules/nothing-here']);
    expect(groups()).not.toContain(first);

    await userEvent.click(
      needed(room.querySelector(`fieldset[aria-label="${OPTIONS}"] button`), 'first of the groups'),
    );

    expect(search.value).toBe('');
    expect(groups()).toContain(first);
  });

  it('closes a list by Escape and keeps the page', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show();
    await press(room, OPTIONS);
    await press(room, VICTORY);
    await userEvent.keyboard('{Escape}');

    expect(room.querySelector('[role="listbox"]')).toBeNull();
    expect(room.querySelector('section[data-closes]:not([data-leaving])')).not.toBeNull();
  });

  it('are read only by a guest', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show({ viewer: 'guest' });
    await press(room, OPTIONS);

    expect(pageOf(room)?.querySelectorAll('li')).not.toHaveLength(0);
    expect(pageOf(room)?.querySelectorAll('li button')).toHaveLength(0);
  });
});
