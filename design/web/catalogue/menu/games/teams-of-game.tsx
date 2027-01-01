// Who is in the chosen game: one column for each team, or one list where everybody plays for himself.
import type { JSX } from 'preact';
import { filled } from '#parts/foundations/words/words.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { mapOfGame, teamOf, written } from './known-of-game.ts';
import type { OpenGame, Seated } from './open-games.ts';
import styles from './teams-of-game.module.css';

interface Around {
  readonly game: OpenGame;
}

const Team = ({ players, team }: { readonly players: readonly Seated[]; readonly team: 1 | 2 | undefined }) => (
  <span class={styles['team']}>
    {team !== undefined && <span class={styles['free']}>{filled(texts['players/team'], { team })}</span>}
    {players.map(({ name, rating }, place) => (
      <span class={styles['player']} key={`${name} ${String(place)}`}>
        <span class={styles['name']} title={name}>
          {name}
        </span>
        <span>{written(rating)}</span>
      </span>
    ))}
  </span>
);

const TeamsOfGame = ({ game }: Around): JSX.Element => {
  const free = mapOfGame(game).places.length - game.seated.length;
  const isInTeams = teamOf(game, 1).length > 0;
  return (
    <span class={styles['frame']}>
      <span class={styles['teams']}>
        {isInTeams ? (
          <>
            <Team players={teamOf(game, 1)} team={1} />
            <Team players={teamOf(game, 2)} team={2} />
          </>
        ) : (
          <Team players={game.seated} team={undefined} />
        )}
      </span>
      {free > 0 && <span class={styles['free']}>{free === 1 ? '1 open place' : `${String(free)} open places`}</span>}
    </span>
  );
};

export { TeamsOfGame };
