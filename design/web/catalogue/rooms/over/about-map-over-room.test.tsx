// The map in use, large, over the whole room: it opens from the name of the map, shows or hides the deposits, and leads to the
// Choice of maps and to the weather.
import { describe, expect, it, vi } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { buttonOf, press } from './pressed-in-room.ts';

const PC: Screen = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 };
const NAME = "Seton's Clutch";
/** How far two sides of a picture may differ that are drawn in whole points. */
const CLOSE = 1;

const pageOf = (room: Element, name = NAME): Element | null =>
  room.querySelector(`section[data-closes][aria-label="${name}"]`);
const pictureIn = (room: Element): Element | null | undefined =>
  pageOf(room)?.querySelector(':is([data-size="large"], [data-size="tile"])');
const findsIn = (room: Element): number => pictureIn(room)?.querySelector('svg')?.childElementCount ?? 0;

const boxOf = (element: Element | null | undefined): DOMRect => element?.getBoundingClientRect() ?? new DOMRect();

/** The same words stand under the map of the room too. */
const wantedIn = (room: Element, words: string): HTMLElement => buttonOf(pageOf(room) ?? room, words);

/** What is wrong with how the picture and the facts of the map stand on a screen. */
const faultsOf = (room: Element, screen: Screen): readonly string[] => {
  const picture = boxOf(pictureIn(room));
  const facts = boxOf(pageOf(room)?.querySelector('dl'));
  const faults = {
    'the facts go over the edge': facts.right > screen.wide || facts.width === 0,
    'the facts lie on the picture': facts.left < picture.right && facts.top < picture.bottom,
    'the picture goes over the edge': picture.right > screen.wide || picture.left < 0,
    'the picture is no square': Math.abs(picture.width - picture.height) > CLOSE || picture.width === 0,
  };
  return Object.entries(faults)
    .filter(([, isSo]) => isSo)
    .map(([fault]) => fault);
};

const open = async (): Promise<HTMLElement> => {
  const show = await roomOn(PC);
  const room = show();
  await press(room, NAME);
  return room;
};

const WAYS = {
  Back: async (room: Element): Promise<void> => {
    await press(room, texts['actions/back']);
  },
  Escape: async (): Promise<void> => {
    await userEvent.keyboard('{Escape}');
  },
};

describe('the map in use, large', () => {
  it.each(Object.entries(WAYS))('covers the room, and goes back to its name by %s', async (_name, goBack) => {
    expect.hasAssertions();

    const room = await open();

    expect(JSON.stringify(pageOf(room)?.getBoundingClientRect())).toBe(
      JSON.stringify(new DOMRect(0, 0, innerWidth, innerHeight)),
    );

    await goBack(room);

    await vi.waitFor(() => {
      expect(pageOf(room)).toBeNull();
      expect(document.activeElement).toBe(buttonOf(room, NAME));
    });
  });

  it('shows the deposits until they are not wanted', async () => {
    expect.hasAssertions();

    const room = await open();

    expect(findsIn(room)).toBeGreaterThan(1);

    await userEvent.click(buttonOf(room, texts['maps/show-finds']));

    expect(findsIn(room)).toBe(0);
  });

  it('leads to the choice of maps', async () => {
    expect.hasAssertions();

    const room = await open();
    await userEvent.click(wantedIn(room, texts['maps/change']));

    await vi.waitFor(() => {
      expect(pageOf(room, texts['maps/title'])).not.toBeNull();
    });
  });

  it('leads to the weather among the game options', async () => {
    expect.hasAssertions();

    const room = await open();
    await press(room, texts['maps/weather-and-time']);

    const options = pageOf(room, texts['rules/game-options']);

    expect(options?.textContent).toContain('Weather');
    expect(options?.querySelector('input')?.value).toBe(texts['maps/weather']);
  });

  it('is only read by a guest', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC);
    const room = show({ opens: 'map', viewer: 'guest' });

    await expect.poll(() => pageOf(room)?.textContent).toContain(texts['maps/time-of-day']);

    expect(pageOf(room)?.textContent).not.toContain(texts['maps/change']);
  });

  it.each(SCREENS)('has its picture square and whole beside its facts on $name', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    const room = show({ opens: 'map' });

    await expect.poll(() => pictureIn(room)).toBeInstanceOf(Element);

    expect(faultsOf(room, screen)).toStrictEqual([]);
  });
});
