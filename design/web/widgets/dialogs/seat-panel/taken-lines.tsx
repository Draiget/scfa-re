// TakenLines: what can be changed about a place that somebody has, in one order. The move and the buttons
// Belong to a place that is not the player's own.
import type { JSX } from 'preact';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import type { ColourName } from './colour-cell.tsx';
import { ColourLine } from './colour-line.tsx';
import { FactionLine } from './faction-line.tsx';
import { MoveToLine } from './move-to-line.tsx';
import styles from './seat-panel.module.css';
import { TeamLine } from './team-line.tsx';

type FactionName = NonNullable<SeatPanelProperties['faction']>;

interface TakenLineProperties extends Pick<SeatPanelProperties, 'colour' | 'faction' | 'holder' | 'team'> {
  readonly free: readonly number[];
  readonly onColour: (colour: ColourName) => void;
  readonly onFaction: (faction: FactionName | undefined) => void;
  readonly onMoreAi: () => void;
  readonly onMoveTo: (place: number) => void;
  readonly onRemove: () => void;
  readonly onTeam: (team: number) => void;
  readonly places: number;
  readonly used: readonly ColourName[];
}

const TakenLines = (given: TakenLineProperties): JSX.Element => {
  const { colour, faction, free, holder, places, team, used } = given;
  const { onColour, onFaction, onMoreAi, onMoveTo, onRemove, onTeam } = given;
  return (
    <>
      <div class={styles['section']}>
        <FactionLine faction={faction} onChoose={onFaction} />
        <TeamLine onChoose={onTeam} team={team} />
        <ColourLine colour={colour} onChoose={onColour} used={used} />
        {holder !== 'own' && <MoveToLine free={free} onMove={onMoveTo} places={places} />}
      </div>
      {holder !== 'own' && (
        <div class={styles['actions']}>
          {holder === 'computer' && <Button label={texts['actions/change-ai']} onActivate={onMoreAi} size="small" />}
          <Button kind="leave" label={texts['players/remove']} onActivate={onRemove} size="small" />
        </div>
      )}
    </>
  );
};

export { TakenLines };
