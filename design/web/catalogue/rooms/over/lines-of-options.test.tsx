// On every screen each line of the game options is as high as its words, so that none lies over the next one.
import { describe, expect, it } from 'vitest';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { SCREENS } from '#testing/listed-screens.ts';

const LINES = 'section[data-closes] li';

/** Whether a part of the line stands out beneath its lower edge. */
const standsOut = (line: Element): boolean => {
  const edge = line.getBoundingClientRect().bottom;
  return [...line.querySelectorAll('*')].some((one) => one.getBoundingClientRect().bottom > edge + 1);
};

describe('the lines of the game options', () => {
  it.each(SCREENS)('hold their words on $name', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    const room = show({ opens: 'options' });

    await expect.poll(() => room.querySelectorAll(LINES).length).toBeGreaterThan(0);

    const lines = [...room.querySelectorAll(LINES)];

    expect(lines.filter((line) => standsOut(line)).map((line) => line.textContent)).toStrictEqual([]);
  });
});
