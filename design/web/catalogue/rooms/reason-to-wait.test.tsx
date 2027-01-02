// The foot of the room says what is true: why the game cannot start, before and after the player says that he is ready.
import { h, render } from 'preact';
import { describe, expect, it } from 'vitest';
import { page } from 'vitest/browser';
import { HeldRoom } from './held-room.tsx';
import type { Look } from './demo-room.tsx';

interface Case {
  readonly after: string;
  readonly before: string;
  readonly places: number;
  readonly situation: Look['situation'];
  readonly starts: boolean;
  readonly viewer: Look['viewer'];
}

const WIDE = 1600;
const HIGH = 900;
const NOT_READY = 'You are not ready yet';
const NOBODY = 'Add at least one opponent';
const LATE = 'Waiting for M3RT1N99';
const HIS = 'Waiting for SergiusDu';
const LOST = 'M3RT1N99 is not linked';

const CASES: readonly Case[] = [
  { after: LATE, before: NOT_READY, places: 8, situation: 'filled', starts: false, viewer: 'host' },
  { after: '', before: NOT_READY, places: 2, situation: 'filled', starts: true, viewer: 'host' },
  { after: NOBODY, before: NOBODY, places: 8, situation: 'empty', starts: false, viewer: 'host' },
  { after: LOST, before: LOST, places: 8, situation: 'lost-connection', starts: false, viewer: 'host' },
  { after: HIS, before: NOT_READY, places: 8, situation: 'filled', starts: false, viewer: 'guest' },
];

const show = async ({ places, situation, viewer }: Omit<Case, 'after' | 'before' | 'starts'>): Promise<void> => {
  await page.viewport(WIDE, HIGH);
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(h(HeldRoom, { faction: 'uef', form: 'wide', places, situation, viewer }), place);
};

const foot = (): string => document.querySelector('footer output')?.textContent ?? 'no foot';
/** Launch, where it can be pressed. */
const launch = (): readonly Element[] =>
  [...document.querySelectorAll('footer button[aria-label="Launch game"]')].filter(
    (button) => button.ariaDisabled !== 'true' && !button.matches(':disabled'),
  );
const ready = (): HTMLElement | null => document.querySelector('footer button[aria-label="Ready"]');

describe('the foot of the room', () => {
  it.each(CASES)('says to the $viewer of $places places, $situation: $before, then $after', async (one) => {
    expect.hasAssertions();

    await show(one);

    expect(foot()).toBe(one.before);

    ready()?.click();

    await expect.poll(foot).toBe(one.after);

    expect(launch()).toHaveLength(Number(one.starts));

    ready()?.click();

    await expect.poll(foot).toBe(one.before);
  });

  it('asks an observer for nothing, and a skirmish only for an opponent', async () => {
    expect.hasAssertions();

    await show({ places: 8, situation: 'filled', viewer: 'observer' });

    expect(foot()).toBe(HIS);

    await show({ places: 8, situation: 'filled', viewer: 'alone' });

    expect(foot()).toBe('');

    await show({ places: 8, situation: 'empty', viewer: 'alone' });

    expect(foot()).toBe(NOBODY);
  });
});
