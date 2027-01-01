// PlaceCell: the number of a place in its colour. Who may change the colour presses it.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { texts } from '#generated/foundations/values.ts';
import { PlaceDiamond } from '#parts/components/data-display/place-diamond/place-diamond.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-row.module.css';

type Around = Pick<PlayerRowProperties, 'colour' | 'onColour' | 'place' | 'still'>;

const PlaceCell = ({ colour, onColour, place, still = first.still }: Around): JSX.Element => {
  const words = filled(texts['players/colour'], { place });
  return (
    <Pressable class={styles['cell']} label={words} onActivate={onColour} still={still} tip={words}>
      <PlaceDiamond colour={colour} kind="taken" place={place} />
    </Pressable>
  );
};

export { PlaceCell };
