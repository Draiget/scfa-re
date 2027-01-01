// What stands on both sides of the battle on a very wide screen: its picture mirrored, drawn again for each one of the film,
// So that the film is played once only and its sides never lag behind it.
import type { RefObject } from 'preact';
import { useEffect, useRef } from 'preact/hooks';

const MIRRORED = -1;

interface Middle {
  readonly height: number;
  readonly picture?: HTMLImageElement | HTMLVideoElement;
  readonly width: number;
}

/** What is seen in the middle: the film while it plays, the still before it. */
const middleOf = (place: HTMLElement, plays: boolean): Middle => {
  const film = place.querySelector('video');
  const still = place.querySelector('img');
  if (plays && film !== null) {
    return { height: film.videoHeight, picture: film, width: film.videoWidth };
  }
  return still === null
    ? { height: 0, width: 0 }
    : { height: still.naturalHeight, picture: still, width: still.naturalWidth };
};

const paint = (place: HTMLElement, plays: boolean): void => {
  const { height, picture, width } = middleOf(place, plays);
  if (picture === undefined) {
    return;
  }
  for (const side of place.querySelectorAll('canvas')) {
    // A new size empties a canvas: it is set only where it differs.
    if (side.width !== width || side.height !== height) {
      Object.assign(side, { height, width });
    }
    const pen = side.getContext('2d');
    pen?.setTransform(MIRRORED, 0, 0, 1, width, 0);
    pen?.drawImage(picture, 0, 0);
  }
};

/** Draws each picture of the film from now on, until somebody ends it. */
const follow = (place: HTMLElement, ended: Readonly<AbortSignal>): void => {
  if (!ended.aborted) {
    paint(place, true);
    place.querySelector('video')?.requestVideoFrameCallback(() => {
      follow(place, ended);
    });
  }
};

/** Where the battle stands: its sides, if it has any, are kept like its middle. */
const useMirrors = (isMirrored: boolean, plays: boolean): RefObject<HTMLDivElement | null> => {
  const field = useRef<HTMLDivElement>(null);
  useEffect(() => {
    const ended = new AbortController();
    const { current: place } = field;
    if (place !== null && isMirrored && plays) {
      follow(place, ended.signal);
    } else if (place !== null && isMirrored) {
      const draw = (): void => {
        paint(place, false);
      };
      draw();
      place.querySelector('img')?.addEventListener('load', draw, { signal: ended.signal });
    }
    return (): void => {
      ended.abort();
    };
  }, [isMirrored, plays]);
  return field;
};

export { useMirrors };
