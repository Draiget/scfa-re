// GameColumns: puts what it is given for each column into the one grid of the list of custom games. What is missing
// Leaves its room, and a column without room is not seen.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/components/data-display/game-captions.ts';
import type { GameCaptionsProperties } from '#generated/components/data-display/game-captions.ts';
import styles from './game-captions.module.css';

const COLUMN_ORDER = ['picture', 'name', 'tags', 'rating', 'mean', 'players', 'age'] as const;

type Column = (typeof COLUMN_ORDER)[number];

type Cells = Readonly<Partial<Record<Column, VNode | boolean | string | undefined>>>;

interface Around {
  readonly cells: Cells;
  /** How much room a line has, the same as for the captions over it. */
  readonly room: GameCaptionsProperties['room'];
}

const GameColumns = ({ cells, room = first.room }: Around): JSX.Element => (
  <div class={styles['frame']} data-room={room}>
    {COLUMN_ORDER.map((column) => (
      <div class={styles[column]} key={column}>
        {cells[column]}
      </div>
    ))}
  </div>
);

export { GameColumns };
export type { Cells, Column };
