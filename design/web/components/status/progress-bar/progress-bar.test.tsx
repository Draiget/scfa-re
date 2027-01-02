// The bar is filled by just the share that is done, and a piece goes along the whole rail where nobody can tell how much.
import { h, render } from 'preact';
import { describe, expect, it, onTestFinished } from 'vitest';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { ProgressBar } from './progress-bar.tsx';
import styles from './progress-bar.module.css';

/** What rounding may move an edge by. */
const PIXEL = 1;

/** All of the work, in percent, and a share of it that is no round one. */
const WHOLE = 100;
const SOME = 37;

const shown = (percent?: number): HTMLElement => {
  document.documentElement.dataset['motion'] = 'full';
  const place = document.createElement('div');
  document.body.append(place);
  onTestFinished(() => {
    render(undefined, place);
    place.remove();
  });
  render(h(ProgressBar, { label: texts['menu-games/linking'], percent }), place);
  return place;
};

const edgesOf = (place: HTMLElement, name: string | undefined): DOMRect =>
  place.querySelector(`.${name ?? ''}`)?.getBoundingClientRect() ?? new DOMRect();

/** Where the piece stands at the end of its way. */
const pieceAtItsEnd = (place: HTMLElement): DOMRect => {
  for (const animation of place.getAnimations({ subtree: true })) {
    animation.pause();
    animation.currentTime = Number(animation.effect?.getComputedTiming().duration);
  }
  return edgesOf(place, styles['piece']);
};

describe('the bar of a work', () => {
  it.each([0, SOME, WHOLE])('is filled by %i percent, and has no piece', (percent) => {
    expect.hasAssertions();

    const place = shown(percent);

    expect(place.querySelector('progress')?.position).toBeCloseTo(percent / WHOLE);
    expect(edgesOf(place, styles['piece']).width).toBe(0);
  });

  it('has a piece that goes from one end of the rail just to the other', () => {
    expect.hasAssertions();

    const place = shown();
    const rail = edgesOf(place, styles['frame']);

    expect(place.querySelectorAll('progress:indeterminate')).toHaveLength(1);
    expect(Math.abs(edgesOf(place, styles['piece']).left - rail.left)).toBeLessThanOrEqual(PIXEL);
    expect(Math.abs(pieceAtItsEnd(place).right - rail.right)).toBeLessThanOrEqual(PIXEL);
  });
});
