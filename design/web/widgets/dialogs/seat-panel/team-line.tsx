// TeamLine: the teams of a place, from no team to the eighth, each by its number in a cell. All stand in one row.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { Cell } from './cell.tsx';
import { Line } from './line.tsx';

const TEAMS_LAST = 8;
/** From no team, which is 0. */
const TEAMS: readonly number[] = Array.from({ length: TEAMS_LAST + 1 }, (_none, team) => team);

interface TeamLineProperties {
  readonly onChoose: (team: number) => void;
  readonly team?: number | undefined;
}

const TeamLine = ({ onChoose, team = 0 }: TeamLineProperties): JSX.Element => {
  const cells = TEAMS.map((one) => (
    <Cell
      chosen={one === team}
      key={one}
      label={one === 0 ? texts['players/no-team'] : filled(texts['players/team'], { team: one })}
      onChoose={onChoose}
      value={one}
    >
      {one === 0 ? texts['players/no-team-short'] : String(one)}
    </Cell>
  ));
  return (
    <Line kind="teams" label={texts['players/team-caption']}>
      {cells}
    </Line>
  );
};

export { TeamLine };
