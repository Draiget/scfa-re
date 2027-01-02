// FilterChip: one filter in force, as the chip of Status draws it: pressing it tells the tools its value.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Chip } from '#parts/components/status/chip/chip.tsx';

interface Filter {
  readonly label: string;
  readonly value: string;
}

interface Around {
  readonly chip: Filter;
  /** Called with the filter that was taken away, so whoever placed the tools shows its games again. */
  readonly onUnfilter: (value: string) => void;
}

const FilterChip = ({ chip, onUnfilter }: Around): JSX.Element => {
  const remove = useCallback((): void => {
    onUnfilter(chip.value);
  }, [onUnfilter, chip.value]);
  return <Chip label={chip.label} onRemove={remove} />;
};

export { FilterChip };
export type { Filter };
