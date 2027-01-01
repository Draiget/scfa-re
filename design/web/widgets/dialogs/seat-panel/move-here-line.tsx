// MoveHereLine: the players who can be moved to an open place, by number and name. Of many only the numbers stand here, and the
// Name of each over its button.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Line } from './line.tsx';
import { PlayerToMove } from './player-to-move.tsx';
import type { OtherSeat } from './player-to-move.tsx';

/** So many players stand here by their names; of more, only the numbers have room. */
const NAMED = 7;

interface MoveHereLineProperties {
  readonly onMove: (place: number) => void;
  readonly others: readonly OtherSeat[];
}

const MoveHereLine = ({ onMove, others }: MoveHereLineProperties): JSX.Element => {
  const people = others.map(({ name, place }) => (
    <PlayerToMove key={place} name={name} named={others.length <= NAMED} onMove={onMove} place={place} />
  ));
  return (
    <Line kind="people" label={texts['places/move-here']}>
      {people}
    </Line>
  );
};

export { MoveHereLine };
