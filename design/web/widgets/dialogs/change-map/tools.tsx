// Tools: the search and the filters of the maps, in one row.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import styles from './change-map.module.css';

interface Around {
  /** How many filters stand against the maps. */
  readonly filtersActive: number;
  /** Called when the filters are asked for. */
  readonly onFilters: () => void;
  /** Called with the new words of the search on each keystroke. */
  readonly onSearch: (text: string) => void;
  /** The search as written. */
  readonly search: string;
}

const Tools = ({ filtersActive, onFilters, onSearch, search }: Around): JSX.Element => (
  <>
    <span class={styles['search']}>
      <Field
        hint={texts['samples/search-map']}
        label={texts['samples/search-map']}
        onChange={onSearch}
        value={search}
      />
    </span>
    <Button
      count={filtersActive > 0 ? filtersActive : undefined}
      label={texts['menu/filters']}
      lit={filtersActive > 0}
      onActivate={onFilters}
      sign="filter"
    />
  </>
);

export { Tools };
