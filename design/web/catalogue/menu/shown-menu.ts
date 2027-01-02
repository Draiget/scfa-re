// The whole main menu drawn on a screen, for the tests that measure it.
import { h, render } from 'preact';
import { onTestFinished } from 'vitest';
import { page } from 'vitest/browser';
import type { Screen } from '#testing/listed-screens.ts';
import stage from '#catalogue/stage.module.css';
import { HeldMenu } from './held-menu.tsx';
import { formOfMenu } from './form-of-menu.ts';

/** What rounding may move an edge by. */
const PIXEL = 1;

const shown = async ({ high, input, wide }: Screen, opens?: string, inRoom = false): Promise<HTMLElement> => {
  const { space, ...look } = formOfMenu(wide, high);
  await page.viewport(wide, high);
  Object.assign(document.documentElement.dataset, { faction: 'uef', input, motion: 'reduced', space });
  const place = document.createElement('div');
  document.body.append(place);
  onTestFinished(() => {
    render(undefined, place);
    place.remove();
  });
  render(h('div', { class: stage['screen'] }, h(HeldMenu, { ...look, faction: 'uef', inRoom, opens })), place);
  await document.fonts.ready;
  return place;
};

const rectOf = (place: HTMLElement, found: string): DOMRect =>
  place.querySelector(found)?.getBoundingClientRect() ?? new DOMRect();

/** Which of the pieces do not lie whole in a box. */
const outside = (pieces: readonly Element[], box: Readonly<DOMRect>): readonly string[] =>
  pieces
    .filter((piece) => {
      const { bottom, left, right, top } = piece.getBoundingClientRect();
      return (
        right - left < PIXEL ||
        left < box.left - PIXEL ||
        top < box.top - PIXEL ||
        right > box.right + PIXEL ||
        bottom > box.bottom + PIXEL
      );
    })
    .map(({ textContent }) => textContent);

export { PIXEL, outside, rectOf, shown };
