// GameCaptions: the names of the columns of the custom games, on the same grid as the lines below them. A name that
// Can be sorted by is pressed; its arrow stands outside the name and keeps its place from the start.
import type { JSX } from 'preact';
import type { GameCaptionsProperties } from '#generated/components/data-display/game-captions.ts';
import { texts } from '#generated/foundations/values.ts';
import { GameColumns } from './game-columns.tsx';
import type { Cells } from './game-columns.tsx';
import { SortableCaption } from './sortable-caption.tsx';
import styles from './game-captions.module.css';

interface Around extends Omit<GameCaptionsProperties, 'onSort'> {
  /** The column the list is sorted by, as whoever placed the captions names it. */
  readonly by: string;
  /** Whether the list stands sorted from the largest down. */
  readonly down?: boolean;
  /** Called with the column, so whoever placed the captions sorts the list by it. */
  readonly onSort: (column: string) => void;
}

const captionsOf = ({ by, down = true, onSort }: Around): Cells => ({
  age: (
    <SortableCaption
      active={by === 'Age'}
      down={down}
      leading
      label={texts['menu-games/open-for']}
      onSort={onSort}
      sortBy="Age"
    />
  ),
  mean: (
    <SortableCaption
      active={by === 'Rating'}
      down={down}
      leading
      label={texts['menu-games/average']}
      onSort={onSort}
      sortBy="Rating"
    />
  ),
  name: (
    <SortableCaption
      active={by === 'Title'}
      down={down}
      leading={false}
      label={texts['menu-games/game']}
      onSort={onSort}
      sortBy="Title"
    />
  ),
  players: (
    <SortableCaption
      active={by === 'Players'}
      down={down}
      leading
      label={texts['menu-games/players']}
      onSort={onSort}
      sortBy="Players"
    />
  ),
});

const GameCaptions = (given: Around): JSX.Element => (
  <div class={styles['line']}>
    <GameColumns cells={captionsOf(given)} room={given.room} />
  </div>
);

export { GameCaptions };
