// UnitColumn: the units of one faction in a group.
import type { JSX } from 'preact';
import { UnitTile } from '#parts/components/data-display/unit-tile/unit-tile.tsx';
import { ALONE, BY_PRESET } from '#parts/foundations/bans/bans.ts';
import type { Bans, UnitLine } from '#parts/foundations/bans/bans.ts';
import { factionOf } from '#parts/foundations/bans/names.ts';
import styles from './ban-units.module.css';

/** How large the pictures are. */
type Size = 'large' | 'middle' | 'small';

interface Given {
  readonly bans: Bans;
  readonly onUnit: (place: number) => void;
  readonly places: readonly number[];
  readonly size: Size;
  /** All units. */
  readonly units: readonly UnitLine[];
}

const banOf = (mark: number | undefined): 'alone' | 'none' | 'preset' => {
  if (mark === ALONE) {
    return 'alone';
  }
  return mark === BY_PRESET ? 'preset' : 'none';
};

const UnitColumn = ({ bans, onUnit, places, size, units }: Given): JSX.Element => (
  <div class={styles['tiles']}>
    {places.map((place) => {
      const unit = units[place];
      return (
        unit !== undefined && (
          <UnitTile
            ban={banOf(bans.marks[place])}
            faction={factionOf(unit)}
            ground={unit.ground}
            key={place}
            name={unit.kind}
            onPress={onUnit}
            picture={unit.picture}
            place={place}
            size={size}
          />
        )
      );
    })}
  </div>
);

export { UnitColumn };
export type { Size };
