// Another look at the room from the toolbar: the room stays, with what is open in it, and its map is never without its picture.
import { describe, expect, it } from 'vitest';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { press } from './over/pressed-in-room.ts';
import { needed, square } from './shown-map.ts';
import { roomOn } from './shown-room.ts';

const PC = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 } as const;
const ENOUGH_FRAMES = 30;
const SIXTEEN = 16;
/** As many places as the maps of the toolbar have. */
const COUNTS = Object.values({ eight: 8, four: 4, sixteen: SIXTEEN, twelve: 12, two: 2 });
const MAPS = `section[aria-label="${texts['maps/title']}"]`;

/** The map has a picture that is seen. */
const isMapSeen = (): boolean =>
  [...square().querySelectorAll('img')].some(
    (image) => image.complete && image.naturalWidth > 0 && getComputedStyle(image).opacity === '1',
  );

/** In how many of the next frames the map has no picture that is seen. */
const emptyFrames = async (frames: number): Promise<number> => {
  const { promise, resolve } = Promise.withResolvers<number>();
  const seen: boolean[] = [];
  const look = (): void => {
    seen.push(isMapSeen());
    if (seen.length < frames) {
      requestAnimationFrame(look);
      return;
    }
    resolve(seen.filter((one) => !one).length);
  };
  requestAnimationFrame(look);
  return await promise;
};

describe('the room when the toolbar asks for another look', () => {
  it.each([{ places: SIXTEEN }, { viewer: 'guest' }, { faction: 'cybran' }, { situation: 'lost-connection' }] as const)(
    'keeps a whole map in every frame with %j',
    async (look) => {
      expect.hasAssertions();

      const show = await roomOn(PC, 'full');
      const room = show();

      await expect.poll(isMapSeen).toBe(true);

      const before = needed(room.querySelector('main'), 'frame');
      show(look);

      await expect(emptyFrames(ENOUGH_FRAMES)).resolves.toBe(0);

      expect(room.querySelector('main')).toBe(before);
    },
  );

  it('keeps the page open that is open', async () => {
    expect.hasAssertions();

    const show = await roomOn(PC, 'full');
    const room = show();
    await press(room, texts['maps/change']);

    await expect.poll(() => room.querySelector(MAPS)).not.toBeNull();

    const opened = room.querySelector(MAPS);
    show({ faction: 'cybran' });
    await emptyFrames(2);

    expect(room.querySelector(MAPS)).toBe(opened);
  });

  it.each(COUNTS.flatMap((from) => COUNTS.filter((to) => to !== from).map((to) => ({ from, to }))))(
    'goes from $from places to $to',
    async ({ from, to }) => {
      expect.hasAssertions();

      const show = await roomOn(PC);
      show({ places: from });
      show({ places: to });

      expect(square().querySelectorAll('svg button')).toHaveLength(to);
    },
  );
});
