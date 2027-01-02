// MapLayers: what lies on a map, from below: its picture, its deposits, the frame, which stands still, and its places.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import type { Find } from '#parts/components/data-display/map-sketch/map-sketch.tsx';
import { MapFinds } from './map-finds.tsx';
import { MapFrame } from './map-frame.tsx';
import { MapLand } from './map-land.tsx';
import { MapStarts } from './map-starts.tsx';
import type { Start, StartsProperties } from './map-starts.tsx';
import styles from './map-picture.module.css';
import { Near } from './near.tsx';
import { WHOLE } from './seen-part.ts';
import type { SeenPart } from './seen-part.ts';
import { useFitting } from './use-fitting.ts';
import { useLaid } from './use-laid.ts';

interface LayersProperties {
  /** The signs of the deposits, where they lie. */
  readonly finds?: readonly Find[] | undefined;
  /** The name of the map, shown where its picture did not come. */
  readonly name?: string | undefined;
  /** What choosing a place asks for, here with the number of its place. */
  readonly onChoose?: ((place: number) => void) | undefined;
  /** What to say where the picture did not come. */
  readonly onFail?: (() => void) | undefined;
  /** The picture of the map. Without it the ground of the square stands alone, and nothing moves. */
  readonly picture?: string | undefined;
  /** How many times the picture has been asked for again: each asking puts its ground anew. */
  readonly retry?: number | undefined;
  /** The same picture at 640 wide, where the square asks for no more. */
  readonly smallPicture?: string | undefined;
  /** The places of the map, in their order. */
  readonly starts?: readonly Start[] | undefined;
  /** The part of the map that is seen. Without it: the whole map. */
  readonly view?: SeenPart | undefined;
  readonly words?: StartsProperties['words'];
}

/** With more of them, the names would cover each other. */
const MOST_NAMED = 8;
const NO_FINDS: readonly Find[] = [];
const NO_STARTS: readonly Start[] = [];

const MapLayers = (given: LayersProperties): JSX.Element => {
  const {
    finds = NO_FINDS,
    onChoose,
    onFail,
    picture,
    retry,
    smallPicture,
    starts = NO_STARTS,
    view = WHOLE,
    words,
  } = given;
  const fitting = useFitting({ picture, scale: view.scale, smallPicture });
  const laid = useLaid({ finds, map: picture, picture: fitting.picture, starts });
  const { onCome, onGone, pictures } = laid;
  const onLost = useCallback((): void => {
    onGone();
    onFail?.();
  }, [onFail, onGone]);
  const named = laid.starts.length > MOST_NAMED ? 'spoken' : words;
  // While the map comes nearer, what lies on it is the same, so it is not put together again for each frame.
  const signs = useMemo(() => <MapFinds finds={laid.finds} />, [laid.finds]);
  const marks = useMemo(
    () => <MapStarts onChoose={onChoose} starts={laid.starts} words={named} />,
    [laid.starts, named, onChoose],
  );
  const land = <MapLand onCome={onCome} onFail={onLost} pictures={pictures} retry={retry} />;
  return (
    <>
      <svg aria-hidden="true" class={styles['ground']} ref={fitting.square}>
        <Near view={view}>
          {land}
          {signs}
        </Near>
      </svg>
      <MapFrame />
      <svg class={styles['marks']}>
        <Near view={view}>{marks}</Near>
      </svg>
    </>
  );
};

export { MapLayers };
export type { LayersProperties };
