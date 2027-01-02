// The rules that the source gives everything that is pressed.
import { h, render } from 'preact';
import { describe, expect, it } from 'vitest';
import { doSteps, letGoOfAll } from '#testing/input-steps.ts';
import { Pressable } from './pressable.tsx';
import type { Marks } from './pressable.tsx';

const nothing = (): void => {
  // The test looks at the state, not at what is asked for.
};

const shown = (): HTMLButtonElement => {
  render(h(Pressable, { children: 'Launch', label: 'Launch', onActivate: nothing }), document.body);
  const button = document.querySelector('button');
  if (button === null) {
    throw new Error('no button is shown');
  }
  return button;
};

const styled = (): Marks => {
  const marks: Marks = { 'data-seen': 'true' };
  if (!Reflect.set(marks, 'style', 'inline-size: 1px')) {
    throw new TypeError('the style is not put on the marks');
  }
  return marks;
};

const shownWith = (marks: Marks, still: boolean): HTMLElement => {
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(h(Pressable, { children: 'Launch', label: 'Launch', marks, onActivate: nothing, still }), place);
  const frame = place.firstElementChild;
  if (!(frame instanceof HTMLElement)) {
    throw new TypeError('no pressable is shown');
  }
  return frame;
};

describe('a pressable', () => {
  it('refuses a style in its marks and takes it away where no type checked the caller', () => {
    expect.hasAssertions();

    expect(shownWith(styled(), false).getAttribute('style')).toBeNull();
    expect(shownWith(styled(), false).dataset['seen']).toBe('true');
    expect(shownWith(styled(), true).getAttribute('style')).toBeNull();
  });

  it('stays pressed by Enter while another key goes up', async () => {
    expect.hasAssertions();

    await letGoOfAll();
    const button = shown();
    await doSteps({ by: 'keyboard', part: button, steps: ['focus', 'press-enter', 'press-space', 'release-space'] });

    expect(button.dataset['pressed']).toBe('true');

    await doSteps({ by: 'keyboard', part: button, steps: ['release-enter'] });

    expect(button.dataset['pressed']).toBeUndefined();
  });
});
