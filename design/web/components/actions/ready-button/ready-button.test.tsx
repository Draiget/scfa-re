// The rules that the source gives the ready button, at the times that an animation has in a browser.
import '#generated/foundations/tokens.css';
import { h, render } from 'preact';
import type { ComponentProps } from 'preact';
import { describe, expect, it } from 'vitest';
import { readyButtonFacts } from '#generated/components/actions/ready-button.facts.ts';
import { ReadyButton } from './ready-button.tsx';

/** Half of the way there and back: slow, as he shall see it and not be driven by it. */
const SLOW = 1600;
const LIT = 1;
const DARK = 0;
/** Twice there and back. */
const HALVES = [LIT, DARK, LIT, DARK, LIT];
const nothing = (): void => {
  // The test looks at the button, not at what it asks for.
};

const SIZES = readyButtonFacts.answers.size;
const STATES = [
  { disabled: false, ready: false },
  { disabled: false, ready: true },
  { disabled: true, ready: false },
  { disabled: true, ready: true },
] as const;

const show = (given: Partial<ComponentProps<typeof ReadyButton>>, motion = 'full'): HTMLButtonElement => {
  document.documentElement.dataset['motion'] = motion;
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(h(ReadyButton, { label: 'Ready', onToggle: nothing, ...given }), place);
  const button = place.querySelector('button');
  if (button === null) {
    throw new Error('no button is shown');
  }
  return button;
};

/** The button, each of its faces, and the box and the word in them. */
const boxesOf = (button: HTMLButtonElement): readonly string[] => {
  const faces = [...button.children].filter((face) => face.textContent !== '');
  const boxes = [button, ...faces.flatMap((face) => [face, ...face.children])].map((piece) => {
    const { height, width, x, y } = piece.getBoundingClientRect();
    return [x, y, width, height].join(' ');
  });
  return [...new Set(boxes)];
};

const repeating = (button: HTMLButtonElement): readonly Animation[] =>
  button.getAnimations({ subtree: true }).filter((one) => one.effect?.getTiming().iterations === Infinity);

/** The light and the shade of the lamp without their colours: what makes it stand high or lie deep. */
const reliefOf = (button: HTMLButtonElement): string => {
  const lamp = button.lastElementChild;
  if (lamp === null) {
    throw new Error('the button has no lamp');
  }
  return getComputedStyle(lamp).boxShadow.replaceAll(/[a-z-]+\([^)]*\)/gu, 'colour');
};

/** How much is seen of the piece that changes, at each end of its way. */
const seenOver = (button: HTMLButtonElement): readonly number[] => {
  const [change] = repeating(button);
  const { effect } = change ?? {};
  if (change === undefined || !(effect instanceof KeyframeEffect) || effect.target === null) {
    throw new Error('nothing repeats');
  }
  const { target } = effect;
  change.pause();
  return HALVES.map((_seen, index) => {
    change.currentTime = index * SLOW;
    return Math.round(Number(getComputedStyle(target).opacity));
  });
};

const rules: Readonly<Record<keyof typeof readyButtonFacts.rules, () => void>> = {
  'calls-until-pressed': () => {
    const calling = show({});

    expect(seenOver(calling)).toStrictEqual(HALVES);

    expect(repeating(show({ ready: true }))).toHaveLength(0);
    expect(repeating(show({ disabled: true }))).toHaveLength(0);
  },
  'keeps-its-box': () => {
    for (const size of SIZES) {
      const [first, ...others] = STATES.map((state) => boxesOf(show({ ...state, size })));

      expect(others).toStrictEqual(others.map(() => first));
    }
  },
  'says-its-state': () => {
    const button = show({});

    expect(button.ariaLabel).toBe('Ready');
    expect(button.ariaPressed).toBe('false');
    expect(
      [...button.children].filter((piece) => piece.ariaHidden !== 'true' && piece.textContent !== ''),
    ).toHaveLength(0);
    expect(show({ ready: true }).ariaPressed).toBe('true');
  },
  'stands-still': () => {
    expect(repeating(show({}, 'reduced'))).toHaveLength(0);

    const [, lamp] = show({}, 'reduced').children;

    expect(lamp === undefined ? '' : getComputedStyle(lamp).opacity).toBe('1');
    expect(repeating(show({ ready: true }, 'reduced'))).toHaveLength(0);
  },
  'stays-raised': () => {
    const calling = reliefOf(show({}));
    const ready = show({ ready: true });

    expect(calling).toContain('inset');
    expect(reliefOf(ready)).toBe(calling);
    expect(ready.getAnimations({ subtree: true })).toStrictEqual([]);

    ready.dataset['pressed'] = '';
    for (const change of ready.getAnimations({ subtree: true })) {
      change.finish();
    }

    expect(reliefOf(ready)).not.toBe(calling);
  },
};

describe('rules', () => {
  it.each(Object.entries(rules))('%s', (_name, holds) => {
    expect.hasAssertions();

    holds();
  });
});
