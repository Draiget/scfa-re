// The film behind the menu: it starts by itself and goes on, and where it cannot be played, or the player asks for less
// Motion, the still stands in its place.
import { h, render } from 'preact';
import { act } from 'preact/test-utils';
import { describe, expect, it, onTestFinished, vi } from 'vitest';
import { page } from 'vitest/browser';
import stage from '#catalogue/stage.module.css';
import { DemoBattle } from './demo-battle.tsx';
import { formOfMenu } from './form-of-menu.ts';
import { FILMS } from './films.ts';
import type { Film } from './films.ts';

const SIDE = 64;
const RATE = 30;
/** The film is handed over in parts, each at once: its beginning, then one for each picture that the coder has taken in. */
const PART_MS = 1;
const PARTS = 6;
const MISSING: readonly Film[] = [{ src: 'data:video/mp4;base64,AAAA', type: 'video/mp4' }];

const nextPicture = async (): Promise<number> => {
  const { promise, resolve } = Promise.withResolvers<number>();
  requestAnimationFrame(resolve);
  return await promise;
};

/** One line in each picture of the screen, so that the recorder has something new each time, until the film is long enough. */
const drawPictures = async (
  pen: Pick<CanvasRenderingContext2D, 'fillRect'> | null,
  isEnough: () => boolean,
  pictures = 0,
): Promise<void> => {
  pen?.fillRect(0, pictures % SIDE, SIDE, 1);
  await nextPicture();
  if (!isEnough()) {
    await drawPictures(pen, isEnough, pictures + 1);
  }
};

/**
 * A short film that the browser records itself, as the film of the battle enters no commit. It is long enough by what its
 * coder has taken in, not by what was drawn: a busy computer may draw all before the coder begins, and the film is empty.
 */
const recorded = async (): Promise<readonly Film[]> => {
  const canvas = Object.assign(document.createElement('canvas'), { height: SIDE, width: SIDE });
  const pen = canvas.getContext('2d');
  const recorder = new MediaRecorder(canvas.captureStream(RATE));
  const { promise: ended, resolve: end } = Promise.withResolvers<unknown>();
  const parts: Blob[] = [];
  recorder.addEventListener('dataavailable', ({ data }) => {
    parts.push(data);
  });
  recorder.addEventListener('stop', end);
  recorder.start(PART_MS);
  await drawPictures(pen, () => parts.length >= PARTS);
  recorder.stop();
  await ended;
  const src = URL.createObjectURL(new Blob(parts, { type: recorder.mimeType }));
  onTestFinished(() => {
    URL.revokeObjectURL(src);
  });
  return [{ src, type: recorder.mimeType }];
};

const timeOf = (film: Pick<HTMLVideoElement, 'currentTime'> | null): number => film?.currentTime ?? 0;

const opacityOf = (place: HTMLElement): readonly string[] =>
  [...place.querySelectorAll('video')].map((film) => getComputedStyle(film).opacity);

const drawn = async (
  motion: 'full' | 'reduced',
  films?: readonly Film[],
  sides?: 'alone' | 'mirrored',
): Promise<HTMLElement> => {
  document.documentElement.dataset['motion'] = motion;
  const place = document.createElement('div');
  document.body.append(place);
  onTestFinished(() => {
    render(undefined, place);
    place.remove();
  });
  await act(() => {
    render(h(DemoBattle, { ...(films && { films }), ...(sides && { sides }) }), place);
  });
  return place;
};

/** Each screen with how many pictures of the battle stand beside each other on it. */
const SCREENS = [
  { high: 900, pictures: 1, wide: 1600 },
  { high: 1000, pictures: 1, wide: 1600 },
  { high: 900, pictures: 1, wide: 1800 },
  // A screen of 16:9 and one of 21:9, less what the bars of a browser take; then one of 32:9 with and without them.
  { high: 880, pictures: 1, wide: 1920 },
  { high: 930, pictures: 1, wide: 2560 },
  { high: 930, pictures: 3, wide: 3840 },
  { high: 1080, pictures: 3, wide: 3840 },
  { high: 900, pictures: 3, wide: 3200 },
] as const;

interface Battle extends Readonly<Record<'left' | 'right', number>> {
  readonly pictures: readonly Readonly<DOMRect>[];
  readonly sides: readonly HTMLCanvasElement[];
}

const HALF = 0.5;
const COVERED = 255;

/** How well a canvas covers what is behind it in its middle: nothing was drawn there where it is 0. */
const coverOf = (canvas: Pick<HTMLCanvasElement, 'getContext' | 'height' | 'width'>): number | undefined =>
  canvas
    .getContext('2d')
    ?.getImageData(canvas.width * HALF, canvas.height * HALF, 1, 1)
    .data.at(-1);

const battleOn = async ({ high, wide }: Readonly<Record<'high' | 'wide', number>>): Promise<Battle> => {
  await page.viewport(wide, high);
  const place = await drawn('reduced', undefined, formOfMenu(wide, high).battle);
  place.className = stage['screen'] ?? '';
  const { left, right } = place.getBoundingClientRect();
  const pictures = [...place.querySelectorAll('canvas, img')].map((one) => one.getBoundingClientRect());
  return { left, pictures, right, sides: [...place.querySelectorAll('canvas')] };
};

describe('the battle behind the menu', () => {
  it.for(SCREENS)('has $pictures of its pictures on $wide x $high, and never a seam in the middle', async (screen) => {
    expect.hasAssertions();

    const { left, pictures, right, sides } = await battleOn(screen);

    expect(pictures).toHaveLength(screen.pictures);
    expect(pictures.filter((one) => Math.abs(one.left + one.right - left - right) <= 1)).toHaveLength(1);
    expect(Math.min(...pictures.map((one) => one.left))).toBeLessThanOrEqual(left);
    expect(Math.max(...pictures.map((one) => one.right))).toBeGreaterThanOrEqual(right);

    await expect.poll(() => sides.map((side) => coverOf(side))).toStrictEqual(sides.map(() => COVERED));
  });

  it('starts by itself without a sound, and goes on without an end', async () => {
    expect.hasAssertions();

    const place = await drawn('full', await recorded());
    const film = place.querySelector('video');

    await expect.poll(() => timeOf(film)).toBeGreaterThan(0);
    await expect.poll(() => film?.dataset['plays']).toBe('true');

    expect(film).toMatchObject({ loop: true, muted: true, paused: false, playsInline: true });
  });

  it('offers forms of the film that this browser can play', async () => {
    expect.hasAssertions();

    const place = await drawn('full');
    const offered = [...place.querySelectorAll('source')].map(({ type }) => type);

    expect(offered).toStrictEqual(FILMS.map(({ type }) => type));
    expect(offered.map((type) => document.createElement('video').canPlayType(type))).toStrictEqual(
      offered.map(() => 'probably'),
    );
  });

  it('leaves the still in sight where the film cannot be played', async () => {
    expect.hasAssertions();

    const place = await drawn('full', MISSING);
    const film = place.querySelector('video');

    await expect.poll(() => film?.networkState).toBe(HTMLMediaElement.NETWORK_NO_SOURCE);

    expect(film?.dataset['plays']).toBeUndefined();
    expect(opacityOf(place)).toStrictEqual(['0']);
  });

  it('is the still alone for who chose less motion here', async () => {
    expect.hasAssertions();

    const place = await drawn('reduced');

    expect(place.querySelector('video')).toBeNull();
    expect(place.querySelector('img')).not.toBeNull();
  });

  it('is the still alone for who asks the system for less motion', async () => {
    expect.hasAssertions();

    vi.stubGlobal('matchMedia', () => Object.assign(new EventTarget(), { matches: true }));
    onTestFinished(() => {
      vi.unstubAllGlobals();
    });
    const place = await drawn('full');

    expect(place.querySelector('video')).toBeNull();
    expect(place.querySelector('img')).not.toBeNull();
  });
});
