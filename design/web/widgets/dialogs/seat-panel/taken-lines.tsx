// What can be changed about a place that somebody has, in one order. The move and the buttons
// Belong to a place that is not the player's own.
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import type { ColourName } from './colour-cell.tsx';
import { ColourLine } from './colour-line.tsx';
import { FactionLine } from './faction-line.tsx';
import { MoveToLine } from './move-to-line.tsx';
import { turned } from './order.ts';
import type { Order, Parts } from './order.ts';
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
  readonly order: Order;
  readonly places: number;
  readonly used: readonly ColourName[];
}

const takenParts = (given: TakenLineProperties): Parts => {
  const { colour, faction, free, holder, order, places, team, used } = given;
  const { onColour, onFaction, onMoreAi, onMoveTo, onRemove, onTeam } = given;
  const lines: Parts = [
    <FactionLine faction={faction} key="faction" onChoose={onFaction} />,
    <TeamLine key="team" onChoose={onTeam} team={team} />,
    <ColourLine colour={colour} key="colour" onChoose={onColour} used={used} />,
    holder !== 'own' && <MoveToLine free={free} key="move" onMove={onMoveTo} places={places} />,
  ];
  return [
    <div class={styles['section']} key="lines">
      {turned(lines, order)}
    </div>,
    holder !== 'own' && (
      <div class={styles['actions']} key="buttons">
        {holder === 'computer' && <Button label={texts['actions/change-ai']} onActivate={onMoreAi} size="small" />}
        <Button kind="leave" label={texts['players/remove']} onActivate={onRemove} size="small" />
      </div>
    ),
  ];
};

export { takenParts };
