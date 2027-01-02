// The list of the players is seen whole on every screen, with any number of places and whoever looks. The chat may
// Scroll, the list never does, and no line moves when players come and go.
import { h, render } from 'preact';
import { describe, expect, it } from 'vitest';
import { page } from 'vitest/browser';
import stage from '#catalogue/stage.module.css';
import { HeldRoom } from './held-room.tsx';
import type { Look } from './demo-room.tsx';
import { ROOMS, formOfScreen, roomsOfScreen } from './form-of-screen.ts';
import { SCREEN_OF } from '#testing/listed-screens.ts';
import type { Screen } from '#testing/listed-screens.ts';

const NAMES: readonly string[] = [...SCREEN_OF.keys()];
const VIEWERS = ['host', 'guest', 'observer', 'alone'] as const;
const SITUATIONS = ['filled', 'empty', 'lost-connection'] as const;
const MOST = 16;
const COUNTS = Array.from({ length: MOST }, (_none, index) => index + 1);
/** What rounding may move an edge by. */
const PIXEL = 1;
const ROUNDED = 0.1;
/** So low that no form of the room has all lines in it. */
const SMALL = { height: 240, width: 640 };

const screenOf = (name: string): Screen => {
  const screen = SCREEN_OF.get(name);
  if (screen === undefined) {
    throw new TypeError(`there is no screen ${name}`);
  }
  return screen;
};

const onScreen = async (name: string): Promise<(look: Partial<Look>) => HTMLElement> => {
  const { high, input, wide } = screenOf(name);
  await page.viewport(wide, high);
  const form = formOfScreen(wide, high);
  Object.assign(document.documentElement.dataset, { input, motion: 'reduced', space: ROOMS[form].space });
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  await document.fonts.ready;
  return (look) => {
    const room = h(HeldRoom, {
      faction: 'uef',
      form,
      places: MOST,
      rooms: roomsOfScreen(wide, high),
      situation: 'filled',
      viewer: 'host',
      ...look,
    });
    render(h('div', { class: stage['screen'] }, room), place);
    return place;
  };
};

const linesIn = (room: Element): readonly Element[] => [...room.querySelectorAll('ul > li:has([data-room])')];

/** The least that a finger or a pointer finds, as the theme of the screen says it. */
const isLow = (line: Element): boolean =>
  line.getBoundingClientRect().height < Number(getComputedStyle(line).getPropertyValue('--least-small')) - ROUNDED;

const isWhole = (line: Element): boolean => {
  const { bottom, left, right, top } = line.getBoundingClientRect();
  const around: Element[] = [document.documentElement];
  for (let outer = line.parentElement; outer !== null; outer = outer.parentElement) {
    if (getComputedStyle(outer).overflow !== 'visible') {
      around.push(outer);
    }
  }
  return around.every((outer) => {
    const edge = outer.getBoundingClientRect();
    return (
      bottom > top &&
      top >= edge.top - PIXEL &&
      bottom <= edge.bottom + PIXEL &&
      left >= edge.left - PIXEL &&
      right <= edge.right + PIXEL
    );
  });
};

/** The controls and the mark of a line are as high as it lets them be, and its name has room. */
const isCut = (line: Element): boolean => {
  const edge = line.getBoundingClientRect();
  const shown = [...line.querySelectorAll('button')].filter((button) => button.checkVisibility());
  return shown.some((button) => {
    const { bottom, left, right, top } = button.getBoundingClientRect();
    return (
      right - left < PIXEL ||
      top < edge.top - PIXEL ||
      bottom > edge.bottom + PIXEL ||
      left < edge.left - PIXEL ||
      right > edge.right + PIXEL
    );
  });
};

const scrollsIn = (line: Element): readonly string[] => {
  const found: string[] = [];
  for (let outer = line.parentElement; outer !== null && outer.localName !== 'main'; outer = outer.parentElement) {
    const { clientHeight, scrollHeight } = outer;
    if (scrollHeight > clientHeight + PIXEL && getComputedStyle(outer).overflowY !== 'visible') {
      found.push(`it needs ${String(scrollHeight)} and has ${String(clientHeight)}`);
    }
  }
  return found;
};

/** What is wrong with the list, in words. */
const faultsIn = (room: Element, count: number): readonly string[] => {
  const lines = linesIn(room);
  const [first] = lines;
  return [
    ...(lines.length === count ? [] : [`${String(lines.length)} lines`]),
    ...(first === undefined ? [] : scrollsIn(first)),
    ...lines.flatMap((line, index) => (isWhole(line) ? [] : [`line ${String(index + 1)} is not whole`])),
    ...lines.flatMap((line, index) => (isLow(line) ? [`line ${String(index + 1)} is too low for a finger`] : [])),
    ...lines.flatMap((line, index) => (isCut(line) ? [`line ${String(index + 1)} cuts a control`] : [])),
  ];
};

const boxesIn = (room: Element): readonly (readonly number[])[] =>
  linesIn(room).map((line) => {
    const { height, left, top, width } = line.getBoundingClientRect();
    return [left, top, width, height];
  });

describe.each(NAMES)('the list of the players on a %s', (name) => {
  it.each(VIEWERS)('shows every place at once, from 1 to 16: %s', async (viewer) => {
    expect.hasAssertions();

    const show = await onScreen(name);
    const faults = COUNTS.flatMap((places) =>
      faultsIn(show({ places, viewer }), places).map((fault) => `${String(places)} places: ${fault}`),
    );

    expect(faults).toStrictEqual([]);
  });

  it('moves no line when players come, go or lose their link', async () => {
    expect.hasAssertions();

    const show = await onScreen(name);
    for (const places of COUNTS) {
      const [filled, ...others] = SITUATIONS.map((situation) => boxesIn(show({ places, situation })));

      expect(others, `${String(places)} places`).toStrictEqual(others.map(() => filled));
    }
  });
});

describe('the check itself', () => {
  it.each(NAMES)('finds a list that has less height than its lines need: %s', async (name) => {
    expect.hasAssertions();

    const show = await onScreen(name);
    await page.viewport(SMALL.width, SMALL.height);
    const room = show({});

    expect(faultsIn(room, MOST)).not.toStrictEqual([]);
  });
});
