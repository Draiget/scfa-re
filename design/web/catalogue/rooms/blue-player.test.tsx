// Whoever looks at the room is the blue player of the UEF, with any number of places, and nobody else is blue.
import { h, render } from 'preact';
import { describe, expect, it } from 'vitest';
import { page } from 'vitest/browser';
import { choices, texts } from '#parts/foundations/tokens/tokens.ts';
import { placesOf } from '#catalogue/players.ts';
import stage from '#catalogue/stage.module.css';
import { HeldRoom } from './held-room.tsx';
import type { Look } from './demo-room.tsx';
import { placesFor } from './demo-players.ts';
import type { Seats, Viewer } from './demo-players.ts';

/** What the samples of the parts may bear. */
interface Given {
  readonly sample?: { readonly given?: { readonly colour?: string; readonly faction?: string } };
}

const LEAST = 2;
const MOST = 16;
const DESK = { high: 900, wide: 1600 };
const COUNTS = Array.from({ length: MOST - LEAST + 1 }, (_none, index) => index + LEAST);
const SEATED: readonly Viewer[] = ['host', 'guest', 'alone'];
const SITUATIONS: readonly Seats['situation'][] = ['filled', 'empty', 'lost-connection'];
const ME = 'Draiget';

const casesOf = (viewers: readonly Viewer[]): readonly Seats[] =>
  viewers.flatMap((viewer) =>
    COUNTS.flatMap((places) => SITUATIONS.map((situation): Seats => ({ places, situation, viewer }))),
  );

const show = async (seats: Partial<Look> & Seats): Promise<Element> => {
  await page.viewport(DESK.wide, DESK.high);
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(h('div', { class: stage['screen'] }, h(HeldRoom, { faction: 'uef', form: 'wide', ...seats })), place);
  return place;
};

const blueIn = (around: Element, where: string): readonly string[] =>
  [...around.querySelectorAll(`${where} [data-player="blue"]`)].map(
    (piece) => piece.closest('button, [data-holder], p')?.textContent ?? '',
  );

const SEVENTH = 7;
const LOOKS = SEATED.flatMap((viewer) => choices.faction.map((faction) => ({ faction, viewer })));
const TAKEN = SEATED.map((viewer) => ({
  at: SEVENTH,
  places: 8,
  situation: 'filled' as const,
  viewer,
}));
/** What names a player: his line, his mark on the map, what he says. */
const NAMED = 'li, [role="group"] svg button, [role="log"] p[data-player]';
const isBlue = (piece: HTMLElement): boolean =>
  piece.dataset['player'] === 'blue' || piece.querySelector('[data-player="blue"]') !== null;

/** Each sample that shows a player in blue, by its file. */
const SAMPLES = Object.entries(import.meta.glob<Given>('../samples/**/*.tsx', { eager: true })).flatMap(
  ([file, { sample }]) =>
    sample?.given?.colour === 'blue' && sample.given.faction !== undefined
      ? [{ faction: sample.given.faction, file }]
      : [],
);

describe('the player at this computer', () => {
  it.each(casesOf(SEATED))('has the blue place of the UEF: $viewer, $places places, $situation', (seats) => {
    expect.hasAssertions();

    const blue = placesFor(seats).filter(({ colour }) => colour === 'blue');

    expect(blue.map(({ faction, holder, name }) => [faction, holder, name])).toStrictEqual([['uef', 'own', ME]]);
  });

  it.each(casesOf(['observer']))('finds blue free when he only looks on: $places places, $situation', (seats) => {
    expect.hasAssertions();

    const places = placesFor(seats);
    const inBlue = places.filter(({ colour }) => colour === 'blue');
    const mine = places.filter(({ name }) => name === ME);

    expect([...inBlue, ...mine]).toStrictEqual([]);
    expect(places.map(({ kind }) => kind)).toContain('open');
  });

  it.each(SEATED)('is blue in the list and on the map: %s', async (viewer) => {
    expect.hasAssertions();

    const room = await show({ places: 8, situation: 'filled', viewer });

    expect(room.querySelectorAll('[data-holder="own"][data-player="blue"]')).toHaveLength(1);
    expect(blueIn(room, '[data-state]').filter((words) => words.includes(ME))).toHaveLength(1);
  });

  it.each(['host', 'guest', 'observer'] as const)('is blue in the chat, and nobody else is: %s', async (viewer) => {
    expect.hasAssertions();

    const room = await show({ places: 8, situation: 'filled', viewer });
    const said = [...room.querySelectorAll<HTMLElement>(`[role="log"] p[data-player]`)];
    const blue = said.filter((line) => line.dataset['player'] === 'blue');

    expect(blue.length).toBeGreaterThan(0);
    expect(blue).toStrictEqual(said.filter((line) => line.textContent.startsWith(ME)));
  });
});

describe('what the preview shows first', () => {
  it('wears the look of the UEF', () => {
    expect.hasAssertions();

    expect(choices.faction[0]).toBe('uef');
  });

  it('gives the blue player of each sample to the UEF', () => {
    expect.hasAssertions();

    const own = placesOf(MOST).filter(({ colour }) => colour === 'blue');

    expect(own.map(({ faction, holder }) => [faction, holder])).toStrictEqual([['uef', 'own']]);
    expect(SAMPLES.length).toBeGreaterThan(0);
    expect(SAMPLES.filter(({ faction }) => faction !== 'uef')).toStrictEqual([]);
  });

  it.each(LOOKS)('is You, and blue wherever he is named, and nobody else is: $viewer, $faction', async (look) => {
    expect.hasAssertions();

    const room = await show({ places: 8, situation: 'filled', ...look });
    const named = [...room.querySelectorAll<HTMLElement>(NAMED)];
    const his = named.filter(({ textContent }) => textContent.includes(ME));

    expect(his.length).toBeGreaterThan(1);
    expect(named.filter((piece) => isBlue(piece))).toStrictEqual(his);
    expect(his.filter((piece) => piece.matches('li')).map(({ textContent }) => textContent)).toStrictEqual([
      expect.stringContaining(texts['players/you']),
    ]);
  });

  it.each(TAKEN)('stays blue on the place that he takes: $viewer, place $at', (seats) => {
    expect.hasAssertions();

    const blue = placesFor(seats).filter(({ colour }) => colour === 'blue');

    expect(blue.map(({ name, place }) => [name, place])).toStrictEqual([[ME, seats.at]]);
  });
});
