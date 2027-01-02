// The rules that the source gives the ready button, at the times that an animation has in a browser.
import '#generated/foundations/tokens.css';
import { h, render } from 'preact';
import type { ComponentProps } from 'preact';
import { describe, expect, it } from 'vitest';
import { readyButtonFacts } from '#generated/components/actions/ready-button.facts.ts';
import { ReadyButton } from './ready-button.tsx';

/** Half of the way there and back: fast while the room waits for him, slow once he is ready. */
const FAST = 300;
const SLOW = 1600;
const LIT = 1;
const DARK = 0;
const DIMMED = 0.7;
/** Twice there and back. */
const CALL = [LIT, DARK, LIT, DARK, LIT];
const WINK = [LIT, DIMMED, LIT, DIMMED, LIT];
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

/** How much is seen of the piece that changes, at each end of its way, when half of it takes so long. */
const seenOver = (button: HTMLButtonElement, half: number): readonly number[] => {
  const [change] = repeating(button);
  const { effect } = change ?? {};
  if (change === undefined || !(effect instanceof KeyframeEffect) || effect.target === null) {
    throw new Error('nothing repeats');
  }
  const { target } = effect;
  change.pause();
  return CALL.map((_seen, index) => {
    change.currentTime = index * half;
    return Number(getComputedStyle(target).opacity);
  });
};

/** The colour of the light. */
const colourOf = (button: HTMLButtonElement): string =>
  button.lastElementChild === null ? '' : getComputedStyle(button.lastElementChild).backgroundColor;

const rules: Readonly<Record<keyof typeof readyButtonFacts.rules, () => void>> = {
  'calls-until-pressed': () => {
    const calling = show({});

    expect(seenOver(calling, FAST)).toStrictEqual(CALL);
    expect(colourOf(calling)).not.toBe(colourOf(show({ ready: true })));

    const ready = show({ ready: true });

    expect(seenOver(ready, SLOW)).toStrictEqual(WINK);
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

    ready.dataset['pressed'] = '';
    for (const change of ready.getAnimations({ subtree: true }).filter((one) => !repeating(ready).includes(one))) {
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
