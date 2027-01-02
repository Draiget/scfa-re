// SeatPanel: a place on the map and in the list, and what can be changed about it. Opened from the map, its
// Most used part is the nearest to the pointer and its title the furthest (order.ts); whoever places it says which way it opens.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/seat-panel.ts';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { AiList } from './ai-list.tsx';
import { ClosedSection } from './closed-section.tsx';
import type { ColourName } from './colour-cell.tsx';
import { openParts } from './empty-lines.tsx';
import type { OtherSeat } from './player-to-move.tsx';
import { ordered } from './order.ts';
import type { Parts } from './order.ts';
import { summaryOf, titleOf } from './said-of-place.ts';
import { SeatHeading } from './seat-heading.tsx';
import styles from './seat-panel.module.css';
import { takenParts } from './taken-lines.tsx';

type FactionName = NonNullable<SeatPanelProperties['faction']>;

const NO_AIS: readonly string[] = [];
const NO_FREE: readonly number[] = [];
const NO_OTHERS: readonly OtherSeat[] = [];
const NO_USED: readonly ColourName[] = [];

interface Around
  extends Omit<SeatPanelProperties, 'onAi' | 'onColour' | 'onFaction' | 'onMoveHere' | 'onMoveTo' | 'onTeam'> {
  /** The AIs that can be put in this place, by name. With them the panel shows these and nothing else. */
  readonly ais?: readonly string[];
  /** The open places, by their number. */
  readonly free?: readonly number[];
  /** The other players, by their place and name, who can be moved here. */
  readonly others?: readonly OtherSeat[];
  /** How many places the map has. Without it, as many stand in the panel as the highest one it knows. */
  readonly places?: number;
  /** The colours that another player has already. */
  readonly used?: readonly ColourName[];
  readonly onAi: (name: string) => void;
  readonly onColour: (colour: ColourName) => void;
  readonly onFaction: (faction: FactionName | undefined) => void;
  readonly onMoveHere: (place: number) => void;
  readonly onMoveTo: (place: number) => void;
  readonly onTeam: (team: number) => void;
}

const partsOf = (given: Around): Parts => {
  const { ais = NO_AIS, free = NO_FREE, kind, name, onAi, onOpen, place } = given;
  const { order = first.order, others = NO_OTHERS, still = first.still, used = NO_USED } = given;
  if (ais.length > 0) {
    return [<AiList ais={ais} key="ais" name={name} onChoose={onAi} />];
  }
  if (kind === 'open') {
    return openParts({ ...given, others, still });
  }
  if (kind === 'closed') {
    return [!still && <ClosedSection key="open" onOpen={onOpen} />];
  }
  return still
    ? [
        <p class={styles['summary']} key="summary">
          {summaryOf(given)}
        </p>,
      ]
    : takenParts({ ...given, free, order, places: given.places ?? Math.max(place, ...free), used });
};

const SeatPanel = (given: Around): JSX.Element => {
  const { colour, faction, kind, onClose, order = first.order, place } = given;
  const title = titleOf(given);
  const heading = (
    <SeatHeading
      colour={colour}
      faction={faction}
      key="title"
      kind={kind}
      onClose={onClose}
      place={place}
      title={title}
    />
  );
  return (
    <div class={styles['frame']} data-order={order}>
      <Panel kind="floating" label={title}>
        {ordered(heading, partsOf(given), order)}
      </Panel>
    </div>
  );
};

export { SeatPanel };
