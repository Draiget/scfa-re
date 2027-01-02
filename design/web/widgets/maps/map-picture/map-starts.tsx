// The marks of the places on a map. A mark keeps its size on a map of any size: only its point is a share of the map.
import { h } from 'preact';
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/place-mark.ts';
import type { PlaceMarkProperties } from '#generated/components/data-display/place-mark.ts';
import type { MapPictureProperties } from '#generated/widgets/maps/map-picture.ts';
import { PlaceMark } from '#parts/components/data-display/place-mark/place-mark.tsx';
import { shareOf } from '#parts/components/data-display/map-sketch/share-of.ts';
import styles from './map-picture.module.css';

/** One place of the map: all that its mark shows, and where it begins. */
type Start = Omit<PlaceMarkProperties, 'onChoose' | 'words'> & {
  /** Across the picture, from its left edge: 0 is the edge, 1 the far edge. */
  readonly x: number;
  /** Down the picture, from its upper edge: 0 is the edge, 1 the far edge. */
  readonly y: number;
};

interface StartsProperties {
  readonly onChoose: ((place: number) => void) | undefined;
  readonly starts: readonly Start[];
  readonly words: MapPictureProperties['words'];
}

const MapStarts = ({ onChoose, starts, words = first.words }: StartsProperties): JSX.Element => (
  <>
    {starts.map(({ x, y, ...mark }) => (
      <foreignObject class={styles['mark']} height="1" key={mark.place} width="1" x={shareOf(x)} y={shareOf(y)}>
        <div class={styles['point']}>
          {h(PlaceMark, {
            ...mark,
            onChoose: () => {
              onChoose?.(mark.place);
            },
            words,
          })}
        </div>
      </foreignObject>
    ))}
  </>
);

export { MapStarts };
export type { Start, StartsProperties };
