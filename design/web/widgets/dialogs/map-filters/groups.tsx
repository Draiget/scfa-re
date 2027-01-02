// Groups: the three groups of the filters and the two ticks under them.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { Ticks } from './ticks.tsx';
import styles from './map-filters.module.css';

interface Segment {
  readonly label: string;
  readonly value: string;
}

interface Around {
  /** Only maps with marks for AI are left. */
  readonly ai: boolean;
  /** Whether the maps come with the game or were made by players: all, official or custom. */
  readonly kind: string;
  /** The kinds a map can be narrowed by. */
  readonly kindValues: readonly Segment[];
  /** Called when maps with marks for AI alone are asked for, or taken back. */
  readonly onAi: () => void;
  /** Called with the kind chosen, as written. */
  readonly onKind: (value: string) => void;
  /** Called when older versions too are asked for, or taken back. */
  readonly onOlder: () => void;
  /** Called with the number of places chosen, as written. */
  readonly onPlaces: (value: string) => void;
  /** Called with the size chosen, as written. */
  readonly onSize: (value: string) => void;
  /** Older versions of the maps are left too. */
  readonly older: boolean;
  /** How many places the maps must have, as written. Nothing stands for every count. */
  readonly places: string;
  /** The numbers of places a map can be narrowed by. */
  readonly placesValues: readonly Segment[];
  /** How long a side of the maps must be, as written. Nothing stands for every size. */
  readonly size: string;
  /** The sizes a map can be narrowed by. */
  readonly sizesValues: readonly Segment[];
}

const Groups = ({
  ai,
  kind,
  kindValues,
  onAi,
  onKind,
  onOlder,
  onPlaces,
  onSize,
  older,
  places,
  placesValues,
  size,
  sizesValues,
}: Around): JSX.Element => (
  <>
    <span class={styles['group']}>
      <span class={styles['caption']} title={texts['maps/places']}>
        {texts['maps/places']}
      </span>
      <Segments label={texts['maps/places']} onChoose={onPlaces} value={places} values={placesValues} />
    </span>
    <span class={styles['group']}>
      <span class={styles['caption']} title={texts['maps/size-caption']}>
        {texts['maps/size-caption']}
      </span>
      <Segments label={texts['maps/size-caption']} onChoose={onSize} value={size} values={sizesValues} />
    </span>
    <span class={styles['group']}>
      <span class={styles['caption']} title={texts['maps/kind']}>
        {texts['maps/kind']}
      </span>
      <Segments label={texts['maps/kind']} onChoose={onKind} value={kind} values={kindValues} />
    </span>
    <Ticks ai={ai} older={older} onAi={onAi} onOlder={onOlder} />
  </>
);

export { Groups };
