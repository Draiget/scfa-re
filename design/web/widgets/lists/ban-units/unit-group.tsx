// UnitGroup: the units of one kind, a column for each faction, and the action that bans all of them.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { WordButton } from '#parts/components/actions/word-button/word-button.tsx';
import type { Bans, UnitLine } from '#parts/foundations/bans/bans.ts';
import { areAllBanned } from '#parts/foundations/bans/choices.ts';
import type { SeenGroup } from './seen.ts';
import { UnitColumn } from './unit-column.tsx';
import type { Size } from './unit-column.tsx';
import styles from './ban-units.module.css';

interface Given {
  readonly bans: Bans;
  readonly group: SeenGroup;
  readonly onGroup: (places: readonly number[]) => void;
  readonly onUnit: (place: number) => void;
  readonly size: Size;
  readonly units: readonly UnitLine[];
}

const UnitGroup = ({ bans, group, onGroup, onUnit, size, units }: Given): JSX.Element => {
  const { all, columns, title } = group;
  const isBanned = areAllBanned(bans, all);
  const ban = useCallback((): void => {
    onGroup(all);
  }, [all, onGroup]);
  return (
    <section class={styles['group']}>
      <h3 class={styles['cap']}>
        {title}
        <span class={styles['count']}>{all.length}</span>
        <span class={styles['grow']} />
        <WordButton
          kind={isBanned ? 'plain' : 'ban'}
          label={texts[isBanned ? 'restrictions/allow-all' : 'restrictions/ban-all']}
          onActivate={ban}
        />
      </h3>
      <div class={styles['columns']}>
        {columns.map(({ faction, places }) => h(UnitColumn, { bans, key: faction, onUnit, places, size, units }))}
      </div>
    </section>
  );
};

export { UnitGroup };
