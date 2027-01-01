// PlaceMark: a place on the map, and who has it. Whoever places it puts its middle on the place.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/data-display/place-mark.ts';
import type { PlaceMarkProperties } from '#generated/components/data-display/place-mark.ts';
import { texts } from '#generated/foundations/values.ts';
import { PlaceDiamond } from '#parts/components/data-display/place-diamond/place-diamond.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './place-mark.module.css';

const PlaceMark = ({
  colour,
  faction,
  kind,
  lit = first.lit,
  name,
  onChoose,
  place,
  still = first.still,
  team,
  words = first.words,
}: PlaceMarkProperties): JSX.Element => {
  const marks = useMemo(() => ({ 'data-place': String(place), 'data-words': words }), [place, words]);
  const said = [name ?? filled(texts['players/place'], { place }), team].filter((one) => one !== undefined);
  return (
    <Pressable
      class={styles['frame']}
      label={said.join(', ')}
      lit={lit}
      marks={marks}
      onActivate={onChoose}
      still={still}
    >
      <span class={styles['diamond']}>
        <PlaceDiamond colour={colour} faction={faction} kind={kind} place={place} shows="faction" size="map" />
      </span>
      {team !== undefined && (
        <span class={styles['plate']}>
          {name !== undefined && <span class={styles['name']}>{name}</span>}
          <span class={styles['team']}>{team}</span>
        </span>
      )}
    </Pressable>
  );
};

export { PlaceMark };
