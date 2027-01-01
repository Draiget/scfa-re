// UnitFilters: what of the units is shown: by name, tech level and faction, or only what is banned.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Field } from '#parts/components/input/field/field.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { FACTIONS, FACTION_NAMES } from '#parts/foundations/bans/names.ts';
import { ALL } from './seen.ts';
import type { Filters } from './seen.ts';
import styles from './ban-units.module.css';

interface Given {
  readonly filters: Filters;
  /** Called with what differs from the filters that stand. */
  readonly onFilter: (changes: Partial<Filters>) => void;
}

const TECHS = [
  { label: texts['restrictions/any-tech'], value: '0' },
  ...['1', '2', '3', '4'].map((value) => ({ label: `T${value}`, value })),
];
const EVERY = 'all';
const SIDES = [
  { label: texts['menu-games/kind-all'], value: EVERY },
  ...FACTIONS.map((faction, index) => ({ faction, label: FACTION_NAMES[index] ?? '', value: faction })),
];
const BANNED = 'banned';
const ONLY = [{ label: texts['restrictions/only-banned'], value: BANNED }];

const UnitFilters = ({ filters, onFilter }: Given): JSX.Element => {
  const { faction, find, onlyBanned, tech } = filters;
  const write = useCallback(
    (text: string): void => {
      onFilter({ find: text });
    },
    [onFilter],
  );
  const level = useCallback(
    (value: string): void => {
      onFilter({ tech: Number(value) });
    },
    [onFilter],
  );
  const side = useCallback(
    (value: string): void => {
      onFilter({ faction: FACTIONS.find((one) => one === value) ?? ALL.faction });
    },
    [onFilter],
  );
  const only = useCallback((): void => {
    onFilter({ onlyBanned: !onlyBanned });
  }, [onFilter, onlyBanned]);
  const hint = texts['restrictions/search-unit'];
  return (
    <div class={styles['tools']}>
      <span class={styles['search']}>
        <Field hint={hint} label={hint} onChange={write} value={find} />
      </span>
      <Segments label={texts['restrictions/any-tech']} onChoose={level} value={String(tech)} values={TECHS} />
      <span class={styles['sides']}>
        <Segments label={texts['restrictions/factions']} onChoose={side} value={faction ?? EVERY} values={SIDES} />
      </span>
      <span class={styles['only']}>
        <Segments
          label={texts['restrictions/only-banned']}
          onChoose={only}
          value={onlyBanned ? BANNED : ''}
          values={ONLY}
        />
      </span>
    </div>
  );
};

export { UnitFilters };
