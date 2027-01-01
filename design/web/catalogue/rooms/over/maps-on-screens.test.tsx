// On every screen the maps are chosen from whole pictures: in the place of the map where it is large, else on a page over the
// Whole room.
import { describe, expect, it } from 'vitest';
import { formOfScreen } from '#catalogue/rooms/form-of-screen.ts';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { SCREENS } from '#testing/listed-screens.ts';

const TILES = 'section[data-closes] [data-cards] button';
/** Forms of the room whose map is too small to choose maps in its place. */
const WITHOUT_ROOM = new Set(['flat', 'tall']);

const sizeOf = (element: Element | null): readonly number[] => {
  const { height = 0, width = 0 } = element?.getBoundingClientRect() ?? {};
  return [Math.round(width), Math.round(height)];
};

describe('the maps to choose from', () => {
  it.each(SCREENS)('are whole on $name', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    const room = show({ opens: 'maps' });

    await expect.poll(() => room.querySelectorAll(TILES).length).toBeGreaterThan(1);

    const tiles = [...room.querySelectorAll(TILES)];

    expect(tiles.filter((tile) => tile.clientHeight <= tile.clientWidth).map((tile) => tile.textContent)).toStrictEqual(
      [],
    );

    const [wide] = sizeOf(room.querySelector('section[data-closes]'));

    expect(wide === screen.wide).toStrictEqual(WITHOUT_ROOM.has(formOfScreen(screen.wide, screen.high)));
  });
});
