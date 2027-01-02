// PlaceDiamond: a place of the map, in the colour of the player who has it.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/place-diamond.ts';
import type { PlaceDiamondProperties } from '#generated/components/data-display/place-diamond.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Icon } from '#parts/primitives/graphics/icon/icon.tsx';
import styles from './place-diamond.module.css';

const PlaceDiamond = ({
  colour,
  faction,
  kind = first.kind,
  place,
  shows = first.shows,
  size = first.size,
}: PlaceDiamondProperties): JSX.Element => {
  const isSign = kind === 'taken' && shows === 'faction';
  return (
    <span class={styles['frame']} data-kind={kind} data-player={colour} data-shows={shows} data-size={size}>
      {kind === 'closed' && <Icon sign="lock" size="small" />}
      {isSign ? (
        <span class={styles['sign']}>
          <FactionSign faction={faction} kind="ink" />
        </span>
      ) : (
        <span class={styles['number']}>{place}</span>
      )}
    </span>
  );
};

export { PlaceDiamond };
