// PresetStrip: the units that a ban takes away, small, one beside the other.
import type { JSX } from 'preact';
import { UnitTile } from '#parts/components/data-display/unit-tile/unit-tile.tsx';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import { factionOf } from '#parts/foundations/bans/names.ts';
import styles from './ban-detail.module.css';

interface Given {
  readonly bans: Bans;
  readonly catalogue: Pick<Catalogue, 'units'>;
  readonly places: readonly number[];
}

/** So many units of a kind are shown. The others are counted. */
const MOST = 32;

const PresetStrip = ({ bans, catalogue, places }: Given): JSX.Element => (
  <div class={styles['strip']}>
    {places.slice(0, MOST).map((place) => {
      const unit = catalogue.units[place];
      return (
        unit !== undefined && (
          <UnitTile
            ban={bans.marks[place] === 0 ? 'none' : 'preset'}
            faction={factionOf(unit)}
            ground={unit.ground}
            key={place}
            name={unit.kind}
            picture={unit.picture}
            size="strip"
          />
        )
      );
    })}
    {places.length > MOST && <span class={styles['more']}>{`+ ${String(places.length - MOST)}`}</span>}
  </div>
);

export { PresetStrip };
