// The whole room drawn on a screen, for the tests that measure it or act in it.
import { h, render } from 'preact';
import type { ComponentProps } from 'preact';
import { onTestFinished } from 'vitest';
import { page } from 'vitest/browser';
import stage from '#catalogue/stage.module.css';
import type { Screen } from '#testing/listed-screens.ts';
import { HeldRoom } from './held-room.tsx';
import { ROOMS, formOfScreen, roomsOfScreen } from './form-of-screen.ts';

/** Draws the room with this much other than usual, or draws it again. */
type Show = (changes?: Partial<ComponentProps<typeof HeldRoom>>) => HTMLElement;

const roomOn = async ({ high, input, wide }: Screen, motion: 'full' | 'reduced' = 'reduced'): Promise<Show> => {
  await page.viewport(wide, high);
  const form = formOfScreen(wide, high);
  Object.assign(document.documentElement.dataset, { faction: 'uef', input, motion, space: ROOMS[form].space });
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  onTestFinished(() => {
    render(undefined, place);
  });
  const usual: ComponentProps<typeof HeldRoom> = {
    faction: 'uef',
    form,
    places: 8,
    rooms: roomsOfScreen(wide, high),
    situation: 'filled',
    viewer: 'host',
  };
  await document.fonts.ready;
  return (changes) => {
    render(h('div', { class: stage['screen'] }, h(HeldRoom, { ...usual, ...changes })), place);
    return place;
  };
};

export { roomOn };
export type { Show };
