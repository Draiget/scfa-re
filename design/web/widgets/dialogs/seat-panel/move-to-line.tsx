// MoveToLine: the places of the map by their number. One that somebody has answers nothing and keeps its cell, so that
// The panel stays as it is while players come and go.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { Cell } from './cell.tsx';
import { Line } from './line.tsx';

interface MoveToLineProperties {
  readonly free: readonly number[];
  readonly onMove: (place: number) => void;
  readonly places: number;
}

const MoveToLine = ({ free, onMove, places }: MoveToLineProperties): JSX.Element => {
  const all = Array.from({ length: places }, (_none, index) => index + 1);
  const cells = all.map((place) => (
    <Cell
      disabled={!free.includes(place)}
      key={place}
      label={filled(texts['players/place'], { place })}
      onChoose={onMove}
      value={place}
    >
      {String(place)}
    </Cell>
  ));
  return (
    <Line kind="places" label={texts['places/move-to']}>
      {cells}
    </Line>
  );
};

export { MoveToLine };
