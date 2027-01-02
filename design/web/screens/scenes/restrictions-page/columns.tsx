// Columns: the sets and kinds, all units, and where there is room what is banned. Each scrolls by itself.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useMemo, useRef } from 'preact/hooks';
import { BanKinds } from '#parts/widgets/lists/ban-kinds/ban-kinds.tsx';
import { BanTally } from '#parts/widgets/lists/ban-tally/ban-tally.tsx';
import { BanUnits } from '#parts/widgets/lists/ban-units/ban-units.tsx';
import { ROOMS } from './column-rooms.ts';
import { Sum } from './sum.tsx';
import styles from './restrictions-page.module.css';

interface Given
  extends Omit<ComponentProps<typeof BanKinds>, 'children' | 'key' | 'ref' | 'room'>,
    Omit<ComponentProps<typeof BanUnits>, 'children' | 'key' | 'over' | 'ref' | 'room' | 'size'> {
  readonly faction: ComponentProps<typeof Sum>['faction'];
  readonly form: keyof typeof ROOMS;
  /** What is banned stands over the units, where it has no column of its own. */
  readonly listed: boolean;
  readonly naming: boolean;
}

const Columns = (given: Given): JSX.Element => {
  const { bans, catalogue, choices, faction, filters, form, listed, naming, sets } = given;
  const { onBan, onDrop, onFilter, onGroup, onKeep, onName, onReady, onSet, onUnit, onUnname } = given;
  const content = useRef<HTMLDivElement>(null);
  const { kinds, size, sums, units } = ROOMS[form];
  const shown = { bans, catalogue, choices, onBan };
  const over = useMemo(
    () =>
      listed && !sums ? (
        <BanTally bans={bans} catalogue={catalogue} choices={choices} onBan={onBan} onUnit={onUnit} />
      ) : undefined,
    [bans, catalogue, choices, listed, onBan, onUnit, sums],
  );
  const calls = { onDrop, onKeep, onName, onReady, onSet, onUnname };
  return (
    <div class={styles['columns']} ref={content}>
      {h(BanKinds, { ...shown, ...calls, faction, naming, room: kinds, sets })}
      {h(BanUnits, { ...shown, filters, onFilter, onGroup, onUnit, over, room: units, size })}
      {sums && (
        <Sum
          bans={bans}
          catalogue={catalogue}
          choices={choices}
          faction={faction}
          onBan={onBan}
          onUnit={onUnit}
          within={content}
        />
      )}
    </div>
  );
};

export { Columns };
