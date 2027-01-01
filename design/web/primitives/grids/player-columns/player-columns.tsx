// PlayerColumns: puts what it is given for each column into the one grid of the list. What is missing leaves its room.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/primitives/grids/player-columns.ts';
import type { PlayerColumnsProperties } from '#generated/primitives/grids/player-columns.ts';
import { COLUMN_ORDER } from './column-order.ts';
import type { Column } from './column-order.ts';
import styles from './player-columns.module.css';

type Cells = Readonly<Partial<Record<Column, VNode | boolean | string | undefined>>>;

interface Around extends PlayerColumnsProperties {
  readonly cells: Cells;
}

const PlayerColumns = ({ cells, room = first.room }: Around): JSX.Element => (
  <div class={styles['frame']} data-room={room}>
    {COLUMN_ORDER.map((column) => (
      <div class={styles[column]} key={column}>
        {cells[column]}
      </div>
    ))}
  </div>
);

export { PlayerColumns };
export type { Cells };
