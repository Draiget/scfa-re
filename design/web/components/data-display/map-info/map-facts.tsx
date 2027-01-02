// MapFacts: the name of the map, its size, places and deposits, as one control that opens all that is known of the map.
import type { JSX } from 'preact';
import type { MapInfoProperties } from '#generated/components/data-display/map-info.ts';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { FactWords } from './fact-words.tsx';
import styles from './map-info.module.css';

type Around = Pick<MapInfoProperties, 'hydrocarbon' | 'mass' | 'name' | 'onAbout' | 'places' | 'room' | 'size'>;

const MapFacts = ({ hydrocarbon, mass, name, onAbout, places, room, size }: Around): JSX.Element => {
  const ground = filled(texts['maps/size'], { places, size });
  const said = `${name}, ${ground}`;
  return (
    <Pressable class={styles['about']} label={said} onActivate={onAbout} tip={`${said}. ${texts['maps/about']}`}>
      <Drawing class={styles['sign']} drawn={icons.action.about} />
      <FactWords
        ground={room === 'bare' ? filled(texts['maps/side'], { size }) : ground}
        hydrocarbon={hydrocarbon}
        mass={mass}
        name={name}
      />
    </Pressable>
  );
};

export { MapFacts };
