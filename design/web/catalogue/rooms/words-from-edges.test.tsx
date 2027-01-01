// The words on every button of the room and of a skirmish keep the design's inner space to each edge of it, on every screen.
import { describe, expect, it } from 'vitest';
import { closeIn } from '#testing/close-words.ts';
import { cutIn } from '#testing/cut-words.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { roomOn } from './shown-room.ts';

const PLACES = 16;
/** The button that says what is known of the map. Its name may be of any length and end with three dots, the facts may not. */
const FACTS = `button[aria-label$="${String(PLACES)} places"]`;

describe.each(['host', 'guest', 'alone'] as const)('the buttons of the room for a player who is %s', (viewer) => {
  it.each(SCREENS)('hold their words away from their edges on $name', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);

    expect(closeIn(show({ viewer }))).toStrictEqual([]);
  });

  it.each(SCREENS)('say all facts of the map on $name', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    const facts = [...show({ places: PLACES, viewer }).querySelectorAll<HTMLElement>(FACTS)];

    const cut = facts.flatMap((button) => cutIn(button)).filter((words) => words.includes(' km'));

    expect([facts.length, ...cut]).toStrictEqual([1]);
  });
});
