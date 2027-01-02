// What lies on the map while another picture comes: the map that was there stays whole, its picture with its own deposits
// And places, until the other one can be drawn. So the square is never empty, and no deposit lies on the wrong land.
import { useCallback, useState } from 'preact/hooks';
import type { Find } from '#parts/components/data-display/map-sketch/map-sketch.tsx';
import type { Start } from './map-starts.tsx';

interface Laid {
  readonly finds: readonly Find[];
  /** The map itself, whichever of its pictures is taken. */
  readonly map: string | undefined;
  readonly picture: string | undefined;
  readonly starts: readonly Start[];
}

interface Seen extends Laid {
  /** Called with a picture that can be drawn. */
  readonly onCome: (picture: string) => void;
  /** Called when the picture that is asked for does not come. */
  readonly onGone: () => void;
  /** The pictures that are needed now, the seen one first. */
  readonly pictures: readonly { readonly isCome: boolean; readonly picture: string }[];
}

/** The map of before, whole; but the same map in its other picture has the deposits and places of now. */
const overBefore = (asked: Laid, before: Laid): Laid =>
  before.map === asked.map ? { ...asked, picture: before.picture } : before;

const isSame = (one: Laid | undefined, other: Laid): boolean =>
  one?.picture === other.picture && one?.finds === other.finds && one.starts === other.starts;

const useLaid = (asked: Laid): Seen => {
  const [{ come, held }, setKept] = useState<{ readonly come?: string; readonly held?: Laid }>({});
  const isCome = asked.picture !== undefined && asked.picture === come;
  if (isCome && !isSame(held, asked)) {
    setKept({ come, held: asked });
  }
  const onCome = useCallback((picture: string): void => {
    setKept((kept) => ({ ...kept, come: picture }));
  }, []);
  const onGone = useCallback((): void => {
    setKept({});
  }, []);
  const isBefore = !isCome && asked.picture !== undefined && held !== undefined;
  const seen = isBefore ? overBefore(asked, held) : asked;
  const pictures = [...new Set([seen.picture, asked.picture])]
    .filter((picture) => picture !== undefined)
    .map((picture) => ({ isCome: picture === seen.picture && (isCome || isBefore), picture }));
  return { ...seen, onCome, onGone, pictures };
};

export { useLaid };
