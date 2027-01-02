// PlayerList: the head, and a line for each place, in one column or in two halves with captions of their own.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/lists/player-list.ts';
import type { PlayerListProperties } from '#generated/widgets/lists/player-list.ts';
import { texts } from '#generated/foundations/values.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { ListColumn } from './list-column.tsx';
import { ListHead } from './list-head.tsx';
import type { Asked, Room, Row, RowEvent } from './list-rows.ts';
import styles from './player-list.module.css';

interface Around extends Omit<PlayerListProperties, RowEvent>, Asked {
  /** The places, in their order. */
  readonly rows: readonly Row[];
}

const MOST_IN_ONE_COLUMN = 8;

/** How much room a line has in a half of the list. */
const IN_HALVES: Readonly<Record<Room, Room>> = {
  bare: 'least',
  least: 'least',
  middle: 'bare',
  narrow: 'least',
  wide: 'narrow',
};

const PlayerList = (given: Around): JSX.Element => {
  const {
    linesOnly = first.linesOnly,
    measuring = first.measuring,
    observers,
    observing = first.observing,
    room,
    rows,
    still = first.still,
  } = given;
  const { onFill, onLinks, onMeasure, onObserve, onObservers, onTeams } = given;
  const inHalf = rows.length > MOST_IN_ONE_COLUMN ? IN_HALVES[room] : undefined;
  const half = Math.ceil(rows.length / 2);
  const columns = inHalf === undefined ? [rows] : [rows.slice(0, half), rows.slice(half)];
  return (
    <Panel kind="bare" label={texts['players/title']}>
      {!linesOnly && (
        <ListHead
          observers={observers}
          observing={observing}
          onFill={onFill}
          onObserve={onObserve}
          onObservers={onObservers}
          onTeams={onTeams}
          room={room}
          rows={rows}
          still={still}
        />
      )}
      <div class={styles['columns']} data-lines-only={linesOnly || undefined}>
        {columns.map((column) => (
          <ListColumn
            asked={given}
            captions={!linesOnly}
            key={column[0]?.place}
            measuring={measuring}
            onLinks={onLinks}
            onMeasure={onMeasure}
            room={inHalf ?? room}
            rows={column}
          />
        ))}
      </div>
    </Panel>
  );
};

export { PlayerList };
export type { Row } from './list-rows.ts';
