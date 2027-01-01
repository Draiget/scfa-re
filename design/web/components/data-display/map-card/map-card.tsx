// MapCard: a map as a tile. It is pressed everywhere on it.
import type { JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/data-display/map-card.ts';
import type { MapCardProperties } from '#generated/components/data-display/map-card.ts';
import { texts } from '#generated/foundations/values.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './map-card.module.css';

interface Around extends MapCardProperties {
  /** The picture of the map. Its square stands also before the picture has come. */
  readonly picture?: VNode | undefined;
}

const MapCard = ({
  chosen = first.chosen,
  name,
  onChoose,
  picture,
  places,
  size,
  whole = first.whole,
}: Around): JSX.Element => {
  const marks = useMemo(
    () => ({ 'aria-pressed': String(chosen), 'data-chosen': chosen || undefined, 'data-whole': whole || undefined }),
    [chosen, whole],
  );
  const facts = filled(texts['maps/size'], { places, size });
  return (
    <Pressable class={styles['frame']} label={`${name}, ${facts}`} marks={marks} onActivate={onChoose}>
      <span class={styles['picture']}>{picture}</span>
      <span class={styles['words']}>
        <span class={styles['name']} title={name}>
          {name}
        </span>
        <span class={styles['facts']} title={facts}>
          {facts}
        </span>
      </span>
    </Pressable>
  );
};

export { MapCard };
