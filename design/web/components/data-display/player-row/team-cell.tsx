// The team of a player. A line with the least room shows its number alone, and says the whole words.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { TeamLabel } from '#parts/components/status/team-label/team-label.tsx';
import { filled } from '#parts/foundations/words/words.ts';

const TeamCell = ({ onTeam, room, still = first.still, team }: PlayerRowProperties): JSX.Element | undefined => {
  if (team === undefined) {
    return undefined;
  }
  const label = team === 0 ? texts['players/no-team'] : filled(texts['players/team'], { team });
  const short = team === 0 ? texts['players/no-team-short'] : String(team);
  return <TeamLabel label={label} onChoose={onTeam} short={room === 'least' ? short : undefined} still={still} />;
};

export { TeamCell };
