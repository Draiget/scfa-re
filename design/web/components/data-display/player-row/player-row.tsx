// PlayerRow: one line of the list. All kinds of it have this one frame, and stand on the columns of the list.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Tiles } from '#parts/foundations/icons/drawing/tiles.tsx';
import { PlayerColumns } from '#parts/primitives/grids/player-columns/player-columns.tsx';
import { emptyCells } from './empty-cells.tsx';
import { takenCells } from './taken-cells.tsx';
import styles from './player-row.module.css';

const PlayerRow = (given: PlayerRowProperties): JSX.Element => {
  const {
    changed = first.changed,
    colour,
    holder = first.holder,
    kind,
    link = first.link,
    lit = first.lit,
    relay = first.relay,
    room,
  } = given;
  const isTaken = kind === 'taken';
  return (
    <div
      class={`${styles['frame'] ?? ''} ${(isTaken ? styles['taken'] : undefined) ?? ''}`}
      data-changed={changed || undefined}
      data-holder={isTaken ? holder : undefined}
      data-link={link}
      data-lit={lit || undefined}
      data-player={isTaken ? colour : undefined}
      data-relay={relay || undefined}
    >
      {kind === 'open' && <Tiles class={styles['hatch']} drawn={icons.motif.hatch} />}
      <PlayerColumns cells={isTaken ? takenCells(given) : emptyCells(given)} room={room} />
      {changed && <span aria-hidden="true" class={styles['shine']} />}
    </div>
  );
};

export { PlayerRow };
