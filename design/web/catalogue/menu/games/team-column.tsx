// The players of one team, one under the other, with the name of the team over them where there are teams.
import type { JSX } from 'preact';
import { filled } from '#parts/foundations/words/words.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { written } from './known-of-game.ts';
import type { Seated } from './open-games.ts';
import styles from './teams-of-game.module.css';

interface Around {
  readonly players: readonly Seated[];
  readonly team: 1 | 2 | undefined;
}

const TeamColumn = ({ players, team }: Around): JSX.Element => (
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

export { TeamColumn };
