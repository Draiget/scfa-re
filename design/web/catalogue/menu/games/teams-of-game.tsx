// Who is in the chosen game: one column for each team, or one list where everybody plays for himself.
import type { JSX } from 'preact';
import { mapOfGame, teamOf } from './known-of-game.ts';
import type { OpenGame } from './open-games.ts';
import { TeamColumn } from './team-column.tsx';
import styles from './teams-of-game.module.css';

interface Around {
  readonly game: OpenGame;
}

const TEAMS = [1, 2] as const;
/** Everybody plays for himself: one list, without a name over it. */
const ALONE = [undefined] as const;

const TeamsOfGame = ({ game }: Around): JSX.Element => {
  const free = mapOfGame(game).places.length - game.seated.length;
  const isInTeams = teamOf(game, 1).length > 0;
  return (
    <span class={styles['frame']}>
      <span class={styles['teams']}>
        {(isInTeams ? TEAMS : ALONE).map((team) => (
          <TeamColumn key={team} players={team === undefined ? game.seated : teamOf(game, team)} team={team} />
        ))}
      </span>
      {free > 0 && <span class={styles['free']}>{free === 1 ? '1 open place' : `${String(free)} open places`}</span>}
    </span>
  );
};

export { TeamsOfGame };
