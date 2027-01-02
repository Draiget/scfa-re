// One column of the list: its captions, and a line for each of its places.
import { h } from 'preact';
import type { JSX } from 'preact';
import type { PlayerListProperties } from '#generated/widgets/lists/player-list.ts';
import { PlayerCaptions } from '#parts/components/data-display/player-captions/player-captions.tsx';
import { PlayerRow } from '#parts/components/data-display/player-row/player-row.tsx';
import { eventsAt } from './list-rows.ts';
import type { Asked, Room, Row } from './list-rows.ts';
import styles from './player-list.module.css';

interface ColumnProperties extends Required<Pick<PlayerListProperties, 'measuring' | 'onLinks' | 'onMeasure'>> {
  readonly asked: Asked;
  readonly captions: boolean;
  readonly room: Room;
  readonly rows: readonly Row[];
}

const ListColumn = ({ asked, captions, measuring, onLinks, onMeasure, room, rows }: ColumnProperties): JSX.Element => (
  <div class={styles['column']}>
    {captions && <PlayerCaptions measuring={measuring} onLinks={onLinks} onMeasure={onMeasure} room={room} />}
    <ul class={styles['rows']}>
      {rows.map((row) => (
        <li key={row.place}>{h(PlayerRow, { ...row, ...eventsAt(row.place, asked), room })}</li>
      ))}
    </ul>
  </div>
);

export { ListColumn };
