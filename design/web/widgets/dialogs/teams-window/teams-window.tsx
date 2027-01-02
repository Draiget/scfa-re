// TeamsWindow: the teams of the room, and balancing them.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/teams-window.ts';
import type { TeamsWindowProperties } from '#generated/widgets/dialogs/teams-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { FactRow } from '#parts/components/data-display/fact-row/fact-row.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { TeamsControls } from './teams-controls.tsx';
import styles from './teams-window.module.css';

/** One team of the room: how many players it has and their rating on average. */
interface Team {
  readonly players: number;
  readonly rating: number;
  readonly team: number;
}

type Around = Omit<TeamsWindowProperties, 'onAuto' | 'onFillTeams'> & {
  /** How the teams are made automatically, by its value. */
  readonly auto: string;
  /** Called with the value that was chosen, so whoever placed the window makes the teams that way. */
  readonly onAuto: (value: string) => void;
  /** Called with how many teams the fill uses, so whoever placed the window keeps it. */
  readonly onFillTeams: (value: string) => void;
  /** The teams, in their order. */
  readonly teams: readonly Team[];
};

const TeamsWindow = (given: Around): JSX.Element => {
  const {
    auto,
    closed,
    even,
    filled: filledCount,
    onAuto,
    onBalance,
    onClose,
    onFillTeams,
    onPlaces,
    onUnfill,
    open,
    still = first.still,
    teams,
    teamsToFill,
  } = given;
  const evenValue =
    even === undefined ? texts['room/only-two-teams'] : filled(texts['room/even-percent'], { quality: even });
  return (
    <Window className={styles['frame']} onClose={onClose} title={texts['room/teams-title']}>
      <div class={styles['facts']}>
        {teams.map((team) => (
          <FactRow
            caption={filled(texts['players/team'], { team: team.team })}
            key={team.team}
            value={filled(texts['room/team-players'], { count: team.players, rating: team.rating })}
          />
        ))}
        <FactRow caption={texts['room/how-even']} value={evenValue} />
      </div>
      {!still && (
        <TeamsControls
          auto={auto}
          closed={closed}
          filled={filledCount}
          onAuto={onAuto}
          onBalance={onBalance}
          onFillTeams={onFillTeams}
          onPlaces={onPlaces}
          onUnfill={onUnfill}
          open={open}
          teamsToFill={teamsToFill}
        />
      )}
    </Window>
  );
};

export { TeamsWindow };
export type { Team };
