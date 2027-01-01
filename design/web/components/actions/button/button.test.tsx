// The rules that the source gives the button. What holds for every part is proven in the catalogue's test of all parts.
import '#generated/foundations/tokens.css';
import { render } from 'preact';
import type { VNode } from 'preact';
import { describe, expect, it } from 'vitest';
import { buttonFacts } from '#generated/components/actions/button.facts.ts';
import { middleOf } from '#testing/middle.ts';
import styles from '#testing/place.module.css';
import { Button } from './button.tsx';

const LONG = 'Leave the room and give up the place in it for somebody else, who has waited for a long time already';
const nothing = (): void => {
  // The test looks at the button, not at what it asks for.
};

const show = (parts: VNode | readonly VNode[]): readonly HTMLButtonElement[] => {
  const place = document.createElement('div');
  place.className = styles['row'] ?? '';
  document.body.replaceChildren(place);
  render(parts, place);
  return [...place.querySelectorAll('button')];
};

const only = (parts: VNode): HTMLButtonElement => {
  const [button] = show(parts);
  if (button === undefined) {
    throw new Error('no button is shown');
  }
  return button;
};

const FEW = 9;
const MANY = 10;

const rules: Readonly<Record<keyof typeof buttonFacts.rules, () => void>> = {
  capitals: () => {
    const button = only(<Button kind="main" label="Launch" note="Not yet" onActivate={nothing} />);
    const [label, note] = [...button.querySelectorAll('span > span > span')].map((words) => getComputedStyle(words));

    expect(label?.textTransform).toBe('uppercase');
    expect(label?.letterSpacing).toMatch(/^(?!0px)[\d.]+px$/u);
    expect(note?.textTransform).toBe('none');
    expect(note?.letterSpacing).toBe('normal');
    expect(button.textContent).toBe('LaunchNot yet');
  },
  'kept-count': () => {
    const counts = [0, FEW, MANY];
    const buttons = show(
      counts.map((count) => <Button count={count} key={count} label="Observers" onActivate={nothing} size="small" />),
    );

    expect(new Set(buttons.map((button) => button.getBoundingClientRect().width)).size).toBe(1);
    expect(buttons.map(({ ariaLabel }) => ariaLabel)).toStrictEqual(
      counts.map((count) => `Observers ${String(count)}`),
    );
  },
  'long-words': () => {
    const button = only(<Button label={LONG} onActivate={nothing} />);
    const words = button.querySelector('span span span') ?? button;

    expect(button.getBoundingClientRect().width).toBeLessThanOrEqual(document.body.clientWidth);
    expect(words.scrollWidth).toBeGreaterThan(words.clientWidth);
    expect(getComputedStyle(words).textOverflow).toBe('ellipsis');
  },
  'note-in-title': () => {
    const button = only(<Button kind="quiet" label="Spawn" note={LONG} onActivate={nothing} />);

    expect(button.title).toBe(`Spawn, ${LONG}`);
    expect(button.ariaLabel).toBe(`Spawn, ${LONG}`);
  },
  'same-height': () => {
    const { kind: kinds } = buttonFacts.answers;
    const row = kinds.flatMap((kind) => [
      <Button key={kind} kind={kind} label={kind} onActivate={nothing} />,
      <Button key={`${kind} wide`} kind={kind} label={kind} onActivate={nothing} size="wide" />,
    ]);
    const buttons = show(row);

    expect(buttons).toHaveLength(row.length);
    expect(new Set(buttons.map((button) => button.getBoundingClientRect().height)).size).toBe(1);
    expect(new Set(buttons.map((button) => middleOf(button).y)).size).toBe(1);
  },
  'sign-alone': () => {
    const button = only(<Button label="Launch" onActivate={nothing} sign="map" words="spoken" />);
    const { height, width } = button.getBoundingClientRect();

    expect(width).toBe(height);
    expect(button.textContent).toBe('');
    expect(button.ariaLabel).toBe('Launch');
    expect(only(<Button label="Launch" onActivate={nothing} words="spoken" />).textContent).toBe('Launch');
    expect(only(<Button count={2} label="Launch" onActivate={nothing} sign="map" words="spoken" />).textContent).toBe(
      '2',
    );
  },
};

describe('rules', () => {
  it.each(Object.entries(rules))('%s', (_name, holds) => {
    expect.hasAssertions();

    holds();
  });
});
