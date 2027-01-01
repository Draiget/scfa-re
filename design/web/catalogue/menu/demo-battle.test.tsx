// The film behind the menu: it starts by itself and goes on, and where it cannot be played, or the player asks for less
// Motion, the still stands in its place.
import { h, render } from 'preact';
import { act } from 'preact/test-utils';
import { describe, expect, it, onTestFinished, vi } from 'vitest';
import { DemoBattle } from './demo-battle.tsx';
import { FILMS } from './films.ts';
import type { Film } from './films.ts';

const SIDE = 64;
const PICTURES = 12;
const RATE = 30;
const MISSING: readonly Film[] = [{ src: 'data:video/mp4;base64,AAAA', type: 'video/mp4' }];

const nextPicture = async (): Promise<number> => {
  const { promise, resolve } = Promise.withResolvers<number>();
  requestAnimationFrame(resolve);
  return await promise;
};

/** One line in each picture of the screen, so that the recorder has something new each time. */
const drawPictures = async (pen: Pick<CanvasRenderingContext2D, 'fillRect'> | null, left: number): Promise<void> => {
  pen?.fillRect(0, left, SIDE, 1);
  await nextPicture();
  if (left > 1) {
    await drawPictures(pen, left - 1);
  }
};

/** A short film that the browser records itself, as the film of the battle enters no commit. */
const recorded = async (): Promise<readonly Film[]> => {
  const canvas = Object.assign(document.createElement('canvas'), { height: SIDE, width: SIDE });
  const pen = canvas.getContext('2d');
  const recorder = new MediaRecorder(canvas.captureStream(RATE));
  const { promise, resolve } = Promise.withResolvers<Blob>();
  recorder.addEventListener('dataavailable', ({ data }) => {
    resolve(data);
  });
  recorder.start();
  await drawPictures(pen, PICTURES);
  recorder.stop();
  const src = URL.createObjectURL(await promise);
  onTestFinished(() => {
    URL.revokeObjectURL(src);
  });
  return [{ src, type: recorder.mimeType }];
};

const timeOf = (film: Pick<HTMLVideoElement, 'currentTime'> | null): number => film?.currentTime ?? 0;

const opacityOf = (place: HTMLElement): readonly string[] =>
  [...place.querySelectorAll('video')].map((film) => getComputedStyle(film).opacity);

const drawn = async (motion: 'full' | 'reduced', films?: readonly Film[]): Promise<HTMLElement> => {
  document.documentElement.dataset['motion'] = motion;
  const place = document.createElement('div');
  document.body.append(place);
  onTestFinished(() => {
    render(undefined, place);
    place.remove();
  });
  await act(() => {
    render(h(DemoBattle, films === undefined ? {} : { films }), place);
  });
  return place;
};

describe('the battle behind the menu', () => {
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
