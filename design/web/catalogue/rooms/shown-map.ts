// The room with its map, shown on a screen, and the pieces of the map that tests take hold of.
import { h, render } from 'preact';
import { page } from 'vitest/browser';
import stage from '#catalogue/stage.module.css';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { HeldRoom } from './held-room.tsx';
import { ROOMS, formOfScreen, roomsOfScreen } from './form-of-screen.ts';
import { SCREEN_OF } from '#testing/listed-screens.ts';

const PLACES = 8;
const PIXEL = 1;
const HALF = 0.5;
const TWICE = 2;
const MOST = 8;
const QUARTER = { down: 0.3, left: 0.25 } as const;
const NEARER = -400;
const ALL_THE_WAY = -4000;
const PINCHED = -60;

const needed = <Kind>(found: Kind | null | undefined, what: string): Kind => {
  if (found === null || found === undefined) {
    throw new TypeError(`the room has no ${what}`);
  }
  return found;
};

const show = async (name: string, motion: 'full' | 'reduced' = 'reduced', places: number = PLACES): Promise<void> => {
  const { high, input, wide } = needed(SCREEN_OF.get(name), name);
  await page.viewport(wide, high);
  const form = formOfScreen(wide, high);
  Object.assign(document.documentElement.dataset, { input, motion, space: ROOMS[form].space });
  const room = document.createElement('div');
  document.body.replaceChildren(room);
  const look = {
    faction: 'uef',
    form,
    places,
    rooms: roomsOfScreen(wide, high),
    situation: 'filled',
    viewer: 'host',
  } as const;
  render(h('div', { class: stage['screen'] }, h(HeldRoom, { ...look })), room);
  await document.fonts.ready;
};

const square = (): HTMLElement => needed(document.querySelector<HTMLElement>('[role="group"]'), 'map');
const picture = (): Element => needed(square().querySelector('img'), 'picture of the map');
const whole = (): HTMLButtonElement =>
  needed(
    [...square().querySelectorAll('button')].find(({ textContent }) => textContent === texts['actions/whole-map']),
    'way back to the whole map',
  );
const markOf = (place: number): Element =>
  needed([...square().querySelectorAll('svg button')].at(place - 1), `mark of place ${String(place)}`);

const timesNearer = (): number => picture().getBoundingClientRect().width / square().getBoundingClientRect().width;

/** A point of the square in the window. */
const pointAt = (across: number, down: number): { readonly x: number; readonly y: number } => {
  const { height, left, top, width } = square().getBoundingClientRect();
  return { x: left + width * across, y: top + height * down };
};

/** Which point of the map lies under a point of the window. */
const landAt = ({ x, y }: { readonly x: number; readonly y: number }): readonly number[] => {
  const { height, left, top, width } = picture().getBoundingClientRect();
  return [(x - left) / width, (y - top) / height];
};

/** Where everything in the room stands that is not on the map. */
const beside = (): readonly string[] =>
  [...document.querySelectorAll('main *')]
    .filter((piece) => !square().contains(piece) || piece === square())
    .map((piece) => {
      const { height, width, x, y } = piece.getBoundingClientRect();
      return `${piece.tagName} ${[x, y, width, height].join(' ')}`;
    });

const sizeOf = (piece: Element): readonly number[] => {
  const { height, width } = piece.getBoundingClientRect();
  return [Math.round(width), Math.round(height)];
};

const turn = (
  at: { readonly x: number; readonly y: number },
  turned: Readonly<Partial<Record<'deltaY', number> & Record<'ctrlKey', boolean>>>,
): WheelEvent => {
  const wheel = new WheelEvent('wheel', {
    bubbles: true,
    cancelable: true,
    clientX: at.x,
    clientY: at.y,
    ...turned,
  });
  needed(document.elementFromPoint(at.x, at.y), 'piece there').dispatchEvent(wheel);
  return wheel;
};

const phone = needed(
  [...SCREEN_OF.keys()].find((name) => name.startsWith('740x')),
  'phone',
);
const desk = needed(
  [...SCREEN_OF.keys()].find((name) => name.startsWith('1600x900')),
  'desk',
);

export {
  ALL_THE_WAY,
  HALF,
  MOST,
  NEARER,
  PINCHED,
  PIXEL,
  QUARTER,
  TWICE,
  beside,
  desk,
  landAt,
  markOf,
  needed,
  phone,
  picture,
  pointAt,
  show,
  sizeOf,
  square,
  timesNearer,
  turn,
  whole,
};
