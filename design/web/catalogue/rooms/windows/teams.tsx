// The teams window over the demo room: the teams as the roster has them.
// Balancing, opening places and removing the filled AIs are done to the roster itself. The list and the map then agree with what the window says.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { TeamsWindow } from '#parts/widgets/dialogs/teams-window/teams-window.tsx';
import type { Team } from '#parts/widgets/dialogs/teams-window/teams-window.tsx';
import type { RosterAction, Seat } from '#catalogue/rooms/roster-seats.ts';
import { deviationOf } from './player-facts.ts';

/** The spread of skill the match quality is reckoned with, for every player. */
const SKILL_SPREAD = 250;
/** How even the teams are, at best, in percent. */
const PERCENT = 100;

/** The teams of the taken places, each with its players and their rating on average. */
const teamsOf = (seats: readonly Seat[]): readonly Team[] => {
  const byTeam = new Map<number, readonly Seat[]>();
  for (const seat of seats) {
    if (seat.kind === 'taken' && seat.team !== undefined) {
      byTeam.set(seat.team, [...(byTeam.get(seat.team) ?? []), seat]);
    }
  }
  return [...byTeam.entries()].map(([team, members]) => ({
    players: members.length,
    rating: Math.round(members.reduce((sum, seat) => sum + (seat.rating ?? 0), 0) / members.length),
    team,
  }));
};

/** How even two teams are, in percent, as the lobby reckons it. Without it there are not two teams. */
const evenOf = (seats: readonly Seat[], teams: readonly Team[]): number | undefined => {
  if (teams.length !== 2) {
    return undefined;
  }
  const members = seats.filter((seat) => seat.kind === 'taken' && seat.team !== undefined);
  const noise = members.length * SKILL_SPREAD ** 2;
  const doubt = members.reduce((sum, seat) => sum + deviationOf(seat) ** 2, 0);
  const sumOf = (team: number): number =>
    members.filter((seat) => seat.team === team).reduce((sum, seat) => sum + (seat.rating ?? 0), 0);
  const gap = sumOf(teams[0]?.team ?? 0) - sumOf(teams[1]?.team ?? 0);
  return Math.round(PERCENT * Math.sqrt(noise / (noise + doubt)) * Math.exp(-(gap ** 2) / (2 * (noise + doubt))));
};

interface TeamsDemoProps {
  readonly act: (action: RosterAction) => void;
  readonly auto: string;
  readonly fillTeams: number;
  readonly onClose: () => void;
  readonly seats: readonly Seat[];
  readonly still: boolean;
}

const TeamsDemo = ({ act, auto, fillTeams, onClose, seats, still }: TeamsDemoProps): JSX.Element => {
  const facts = useMemo(() => {
    const teams = teamsOf(seats);
    return {
      closed: seats.filter(({ kind }) => kind === 'closed').length,
      even: evenOf(seats, teams),
      filled: seats.filter(({ filled }) => filled === true).length,
      open: seats.filter(({ kind }) => kind === 'open').length,
      teams,
    };
  }, [seats]);
  const onAuto = useCallback(
    (value: string): void => {
      act({ kind: 'auto', value });
    },
    [act],
  );
  const onFillTeams = useCallback(
    (value: string): void => {
      act({ kind: 'fill-teams', value: Number(value) });
    },
    [act],
  );
  const onBalance = useCallback((): void => {
    act({ kind: 'balance' });
  }, [act]);
  const onPlaces = useCallback((): void => {
    act({ kind: 'all-places' });
  }, [act]);
  const onUnfill = useCallback((): void => {
    act({ kind: 'unfill' });
  }, [act]);
  return (
    <TeamsWindow
      auto={auto}
      closed={facts.closed}
      even={facts.even}
      filled={facts.filled}
      onAuto={onAuto}
      onBalance={onBalance}
      onClose={onClose}
      onFillTeams={onFillTeams}
      onPlaces={onPlaces}
      onUnfill={onUnfill}
      open={facts.open}
      still={still}
      teams={facts.teams}
      teamsToFill={fillTeams}
    />
  );
};

export { TeamsDemo };
