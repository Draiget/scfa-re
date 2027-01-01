// The choice of maps over the map of the room: it covers that side and nothing else, and what is chosen is the map of the room.
import { describe, expect, it, vi } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { buttonOf, press } from './pressed-in-room.ts';

const PC: Screen = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 };
const MAPS = texts['maps/title'];
const SEARCH = texts['samples/search-map'];

const mapsIn = (room: Element): Element | null => room.querySelector(`section[aria-label="${MAPS}"]`);
const tilesIn = (room: Element): readonly Element[] => [
  ...(mapsIn(room)?.querySelectorAll('[data-cards] [aria-pressed]') ?? []),
];

const oneIn = (room: Element, selector: string): Element => {
  const found = room.querySelector(selector);
  if (found === null) {
    throw new TypeError(`nothing is ${selector}`);
  }
  return found;
};

const PHONE: Screen = { high: 844, input: 'touch', name: 'phone', wide: 390 };

const open = async (screen = PC): Promise<HTMLElement> => {
  const show = await roomOn(screen);
  const room = show();
  await press(room, texts['maps/change']);
  return room;
};

const FROM_PAGE = {
  Back: async (room: Element): Promise<void> => {
    await press(room, texts['actions/back']);
  },
  Escape: async (): Promise<void> => {
    await userEvent.keyboard('{Escape}');
  },
};

const WAYS = {
  Escape: async (): Promise<void> => {
    await userEvent.keyboard('{Escape}');
  },
  'its cross': async (room: Element): Promise<void> => {
    const cross = mapsIn(room)?.querySelector<HTMLElement>(`button[aria-label="${texts['actions/close']}"]`);
    cross?.click();
    await Promise.resolve();
  },
};

describe('the choice of maps', () => {
  it('covers the side of the map, and the players beside it can still be pressed', async () => {
    expect.hasAssertions();

    const room = await open();
    const box = mapsIn(room)?.getBoundingClientRect();
    const side = mapsIn(room)?.parentElement?.getBoundingClientRect();

    expect(box?.left).toBe(0);
    expect(box?.height).toBe(innerHeight);
    expect(box?.width).toBe(side?.width);
    expect(buttonOf(room, texts['rules/game-options']).closest('[inert]')).toBeNull();
  });

  it.each(Object.entries(WAYS))('goes by %s, and the map stays', async (_name, goBack) => {
    expect.hasAssertions();

    const room = await open();
    await goBack(room);

    await vi.waitFor(() => {
      expect(mapsIn(room)).toBeNull();
      expect(document.activeElement).toBe(buttonOf(room, texts['maps/change']));
    });

    expect(buttonOf(room, "Seton's Clutch")).toBeInstanceOf(HTMLElement);
  });

  it('gives the room the map that is pressed, with as many places as it has', async () => {
    expect.hasAssertions();

    const room = await open();
    await press(room, 'Arctic Refuge');
    await vi.waitFor(() => {
      expect(mapsIn(room)).toBeNull();
    });

    expect(buttonOf(room, 'Arctic Refuge')).toBeInstanceOf(HTMLElement);
    expect(room.textContent).toContain('3 players have no place on this map');
  });

  it('narrows the maps by the search, and shows all again when none fits', async () => {
    expect.hasAssertions();

    const room = await open();
    const all = tilesIn(room).length;
    const search = oneIn(room, `input[aria-label="${SEARCH}"]`);
    await userEvent.fill(search, 'dark');

    expect(tilesIn(room)).toHaveLength(1);

    await userEvent.fill(search, 'zzz');

    expect(tilesIn(room)).toHaveLength(0);

    await press(room, texts['maps/show-all']);

    expect(tilesIn(room)).toHaveLength(all);
  });

  it('narrows the maps by the filters beside their button, which counts them', async () => {
    expect.hasAssertions();

    const room = await open();
    await press(room, texts['menu/filters']);
    await userEvent.click(oneIn(room, `dialog [aria-label="${texts['maps/places']}"] :nth-child(3)`));

    expect(tilesIn(room).filter((tile) => !tile.textContent.includes('4 places'))).toHaveLength(0);
    expect(buttonOf(room, texts['menu/filters']).textContent).toContain('1');

    await userEvent.keyboard('{Escape}');

    expect(room.querySelector('dialog')).toBeNull();
    expect(mapsIn(room)).not.toBeNull();
  });
});

describe('the choice of maps on a phone', () => {
  it.each(Object.entries(FROM_PAGE))('is as large as the screen, and goes by %s', async (_name, goBack) => {
    expect.hasAssertions();

    const room = await open(PHONE);

    expect(JSON.stringify(mapsIn(room)?.getBoundingClientRect())).toBe(
      JSON.stringify(new DOMRect(0, 0, innerWidth, innerHeight)),
    );

    await goBack(room);

    await vi.waitFor(() => {
      expect(mapsIn(room)).toBeNull();
      expect(document.activeElement).toBe(buttonOf(room, texts['maps/change']));
    });
  });

  it('is narrowed on the page itself, and gives the room the map that is pressed', async () => {
    expect.hasAssertions();

    const room = await open(PHONE);
    await userEvent.click(oneIn(room, `[aria-label="${texts['maps/places']}"] :nth-child(3)`));

    expect(tilesIn(room).filter((tile) => tile.textContent.includes('8 places'))).toHaveLength(0);

    await press(room, 'Arctic Refuge');
    await vi.waitFor(() => {
      expect(mapsIn(room)).toBeNull();
    });

    expect(buttonOf(room, 'Arctic Refuge')).toBeInstanceOf(HTMLElement);
  });
});
