// KindLine: the kinds of one row beside the unit that stands for them.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { UnitTile } from '#parts/components/data-display/unit-tile/unit-tile.tsx';
import type { Bans, Catalogue, KindRow } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { faceOf, factionOf } from '#parts/foundations/bans/names.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';
import { KindButton } from './kind-button.tsx';
import styles from './ban-kinds.module.css';

interface Kinds {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  readonly choices: Choices;
  /** The own faction, whose unit stands for a row. */
  readonly faction: Faction;
  readonly onBan: (key: string) => void;
}

interface Given extends Kinds {
  readonly row: KindRow;
}

const KindLine = ({ bans, catalogue, choices, faction, onBan, row }: Given): JSX.Element => {
  const face = useMemo(() => faceOf(catalogue, row.presets[0]?.key ?? '', faction), [catalogue, faction, row]);
  return (
    <div class={styles['row']}>
      <span class={styles['face']}>
        {face !== undefined && (
          <UnitTile
            faction={factionOf(face)}
            ground={face.ground}
            name={face.kind}
            picture={face.picture}
            size="face"
          />
        )}
      </span>
      <h4 class={styles['name']}>{row.name}</h4>
      <div class={styles['kinds']}>
        {row.presets.map(({ key, word }) => h(KindButton, { ban: key, bans, catalogue, choices, key, onBan, word }))}
      </div>
    </div>
  );
};

export { KindLine };
export type { Kinds };
