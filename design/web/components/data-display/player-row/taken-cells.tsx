// What stands in the line of a place that somebody has.
import { h } from 'preact';
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import type { Cells } from '#parts/primitives/grids/player-columns/player-columns.tsx';
import { computerIn } from './computer-cells.tsx';
import { FactionCell } from './faction-cell.tsx';
import { PlaceCell } from './place-cell.tsx';
import { RatingCell } from './rating-cell.tsx';
import { TeamCell } from './team-cell.tsx';
import { Who } from './who.tsx';

const takenCells = (given: PlayerRowProperties): Cells => {
  const { holder = first.holder, onRemove, still = first.still } = given;
  const faction: JSX.Element = h(FactionCell, given);
  const name: JSX.Element = h(Who, given);
  const place: JSX.Element = h(PlaceCell, given);
  const rating: JSX.Element = h(RatingCell, given);
  const team: JSX.Element = h(TeamCell, given);
  return {
    ...computerIn(given),
    faction,
    name,
    place,
    rating,
    remove: holder !== 'own' && !still && (
      <Button
        kind="quiet"
        label={texts['players/remove']}
        onActivate={onRemove}
        sign="remove"
        size="small"
        words="spoken"
      />
    ),
    team,
  };
};

export { takenCells };
