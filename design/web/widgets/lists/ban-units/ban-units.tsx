// BanUnits: every unit and upgrade of the game, a column for each faction, each to be banned by itself.
import { h } from 'preact';
import type { JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/lists/ban-units.ts';
import type { BanUnitsProperties } from '#generated/widgets/lists/ban-units.ts';
import { texts } from '#generated/foundations/values.ts';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { FactionHeads } from './faction-heads.tsx';
import { columnsOf, seenIn } from './seen.ts';
import type { Filters } from './seen.ts';
import { UnitFilters } from './unit-filters.tsx';
import { UnitGroup } from './unit-group.tsx';
import type { Size } from './unit-column.tsx';
import styles from './ban-units.module.css';

interface Around extends Omit<BanUnitsProperties, 'onBan' | 'onFilter' | 'onGroup' | 'onUnit'> {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  /** The keys that are chosen. */
  readonly choices: Choices;
  /** Which units are shown. */
  readonly filters: Filters;
  /** Stands over the units while it is given: what is banned, where it has no column of its own. */
  readonly over?: VNode | undefined;
  readonly onBan: (key: string) => void;
  /** Called with what differs from the filters that stand. */
  readonly onFilter: (changes: Partial<Filters>) => void;
  /** Called with the places of the units of a group that are seen. */
  readonly onGroup: (places: readonly number[]) => void;
  readonly onUnit: (place: number) => void;
  /** How large the pictures are. */
  readonly size: Size;
}

const BanUnits = (given: Around): JSX.Element => {
  const { bans, catalogue, choices, filters, over, room = first.room, size } = given;
  const { onBan, onFilter, onGroup, onUnit } = given;
  const seen = useMemo(() => seenIn(catalogue, bans, filters), [bans, catalogue, filters]);
  const listed =
    seen.length === 0 ? (
      <p class={styles['nothing']}>{texts['restrictions/nothing-matches']}</p>
    ) : (
      seen.map((group) => h(UnitGroup, { bans, group, key: group.key, onGroup, onUnit, size, units: catalogue.units }))
    );
  return (
    <main class={styles['frame']} data-room={room}>
      <div class={styles['under']} inert={over !== undefined}>
        <UnitFilters filters={filters} onFilter={onFilter} />
        {h(FactionHeads, { bans, catalogue, choices, factions: columnsOf(filters), onBan })}
        <div class={styles['list']}>{listed}</div>
      </div>
      {over !== undefined && <div class={styles['over']}>{over}</div>}
    </main>
  );
};

export { BanUnits };
