// GamesSearch: the search of the games, by the words that are typed.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Field } from '#parts/components/input/field/field.tsx';
import styles from './games-tools.module.css';

interface Around {
  /** Called with the words of the search on each keystroke, so whoever placed the tools filters at once. */
  readonly onSearch: (text: string) => void;
  /** The words of the search, as written. */
  readonly search?: string | undefined;
}

const GamesSearch = ({ onSearch, search }: Around): JSX.Element => (
  <span class={styles['seek']}>
    <Field
      hint={texts['menu/search-games']}
      label={texts['menu/search-games']}
      onChange={onSearch}
      sign="search"
      value={search}
    />
  </span>
);

export { GamesSearch };
