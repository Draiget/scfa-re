// Every panel that opens over the room, of every kind of place and for the host and a guest, on every screen: each button says in
// Words what it does, none has cut words, and the panels of the players and the places stand whole on the screen: only a list of AIs or of places may scroll there.
import { describe, expect, it } from 'vitest';
import { cutIn } from '#testing/cut-words.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { signsAloneIn } from '#testing/signs-alone.ts';
import { OF_PLACES, OF_THE_ROOM } from './panels-to-test.ts';
import { wrongIn } from './shown-panels.ts';

/** How large this panel is, where it does not stand whole on the screen. */
const beyond =
  ({ high, wide }: Screen) =>
  (panel: HTMLElement): readonly string[] => {
    const { height, width } = panel.getBoundingClientRect();
    const isScrolled = [panel, ...panel.querySelectorAll('*')].some(
      (one) =>
        one.scrollHeight > one.clientHeight &&
        /auto|scroll/u.test(getComputedStyle(one).overflowY) &&
        one.querySelector('[role="listbox"]') === null,
    );
    return height > high || width > wide || isScrolled
      ? [`${String(Math.round(width))} by ${String(Math.round(height))}`]
      : [];
  };

describe('a panel over the room', () => {
  it.each(SCREENS)('cuts the words of no button: $name, $wide by $high', async (screen) => {
    expect.hasAssertions();

    await expect(wrongIn(screen, [...OF_PLACES, ...OF_THE_ROOM], cutIn)).resolves.toStrictEqual([]);
  });

  it.each(SCREENS)('has no button with a sign alone: $name, $wide by $high', async (screen) => {
    expect.hasAssertions();

    await expect(wrongIn(screen, [...OF_PLACES, ...OF_THE_ROOM], signsAloneIn)).resolves.toStrictEqual([]);
  });

  it.each(SCREENS)('stands whole beside a player or a place: $name, $wide by $high', async (screen) => {
    expect.hasAssertions();

    await expect(wrongIn(screen, OF_PLACES, beyond(screen))).resolves.toStrictEqual([]);
  });
});
