// SeatPanel: a place on the map and in the list, and what can be changed about it. Its title is first here; whoever
// Places it puts the panel where there is room for it.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/seat-panel.ts';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { texts } from '#generated/foundations/values.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { AiList } from './ai-list.tsx';
import { ClosedSection } from './closed-section.tsx';
import type { ColourName } from './colour-cell.tsx';
import { OpenSection } from './empty-lines.tsx';
import { SeatHeading } from './seat-heading.tsx';
import styles from './seat-panel.module.css';
import { TakenLines } from './taken-lines.tsx';

type FactionName = NonNullable<SeatPanelProperties['faction']>;

const NO_AIS: readonly string[] = [];
const NO_FREE: readonly number[] = [];
const NO_USED: readonly ColourName[] = [];

interface Around extends Omit<SeatPanelProperties, 'onAi' | 'onColour' | 'onFaction' | 'onMoveTo' | 'onTeam'> {
  /** The AIs that can be put in this place, by name. With them the panel shows these and nothing else. */
  readonly ais?: readonly string[];
  /** The open places, by their number. */
  readonly free?: readonly number[];
  /** How many places the map has. Without it, as many stand in the panel as the highest one it knows. */
  readonly places?: number;
  /** The colours that another player has already. */
  readonly used?: readonly ColourName[];
  readonly onAi: (name: string) => void;
  readonly onColour: (colour: ColourName) => void;
  readonly onFaction: (faction: FactionName | undefined) => void;
  readonly onMoveTo: (place: number) => void;
  readonly onTeam: (team: number) => void;
}

const titleOf = ({ kind, name, place }: Around): string => {
  if (name !== undefined) {
    return name;
  }
  if (kind === 'open') {
    return texts['places/open'];
  }
  if (kind === 'closed') {
    return texts['places/closed'];
  }
  return filled(texts['players/place'], { place });
};

const summaryOf = ({ faction, team }: Around): string => {
  const words = team === undefined || team === 0 ? texts['players/no-team'] : filled(texts['players/team'], { team });
  return `${texts[`factions/${faction ?? 'random'}`]}, ${words}`;
};

const openBody = ({ onCloseMex, onClosePlace, onMoreAi, onTake, still = first.still }: Around): JSX.Element => (
  <OpenSection onCloseMex={onCloseMex} onClosePlace={onClosePlace} onMoreAi={onMoreAi} onTake={onTake} still={still} />
);

const takenBody = (given: Around): JSX.Element => {
  const { colour, faction, free = NO_FREE, holder, place, team, used = NO_USED } = given;
  const { onColour, onFaction, onMoreAi, onMoveTo, onRemove, onTeam } = given;
  return (
    <TakenLines
      colour={colour}
      faction={faction}
      free={free}
      holder={holder}
      onColour={onColour}
      onFaction={onFaction}
      onMoreAi={onMoreAi}
      onMoveTo={onMoveTo}
      onRemove={onRemove}
      onTeam={onTeam}
      places={given.places ?? Math.max(place, ...free)}
      team={team}
      used={used}
    />
  );
};

const bodyOf = (given: Around): JSX.Element | false => {
  const { ais = NO_AIS, kind, name, onAi, onOpen, still = first.still } = given;
  if (ais.length > 0) {
    return <AiList ais={ais} name={name} onChoose={onAi} />;
  }
  if (kind === 'open') {
    return openBody(given);
  }
  if (kind === 'closed') {
    return !still && <ClosedSection onOpen={onOpen} />;
  }
  return still ? <p class={styles['summary']}>{summaryOf(given)}</p> : takenBody(given);
};

const SeatPanel = (given: Around): JSX.Element => {
  const { colour, faction, kind, onClose, place } = given;
  const title = titleOf(given);
  return (
    <div class={styles['frame']}>
      <Panel kind="floating" label={title}>
        <SeatHeading colour={colour} faction={faction} kind={kind} onClose={onClose} place={place} title={title} />
        {bodyOf(given)}
      </Panel>
    </div>
  );
};

export { SeatPanel };
