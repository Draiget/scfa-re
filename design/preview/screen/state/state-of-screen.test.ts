// A screen is in one state: what the stage can show is done, and each other one is not.
import { describe, expect, it } from 'vitest';
import { stateOf } from './state-of-screen.ts';

describe('the state of a screen', () => {
  it.each([
    { designed: true, isDrawn: true, state: 'Done' },
    { designed: false, isDrawn: true, state: 'Done' },
    { designed: true, isDrawn: false, state: 'Not done' },
    { designed: false, isDrawn: false, state: 'Not done' },
    { designed: undefined, isDrawn: false, state: undefined },
  ])('is $state when designed is $designed and drawn is $isDrawn', ({ state, ...screen }) => {
    expect(stateOf(screen)).toBe(state);
  });
});
