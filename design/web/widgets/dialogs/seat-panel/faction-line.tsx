// FactionLine: the factions of a place, each by its sign in a cell. Drawn by lot is a cell of its own.
import type { JSX } from 'preact';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { texts } from '#generated/foundations/values.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Cell } from './cell.tsx';
import { Line } from './line.tsx';

type FactionName = NonNullable<SeatPanelProperties['faction']>;

const FACTIONS = ['uef', 'aeon', 'cybran', 'seraphim', undefined] as const;

interface FactionLineProperties {
  readonly faction?: FactionName | undefined;
  readonly onChoose: (faction: FactionName | undefined) => void;
}

const FactionLine = ({ faction, onChoose }: FactionLineProperties): JSX.Element => {
  const cells = FACTIONS.map((one) => (
    <Cell
      chosen={one === faction}
      key={one ?? 'random'}
      label={texts[`factions/${one ?? 'random'}`]}
      onChoose={onChoose}
      value={one}
    >
      <FactionSign faction={one} />
    </Cell>
  ));
  return (
    <Line kind="factions" label={texts['places/faction']} nearest>
      {cells}
    </Line>
  );
};

export { FactionLine };
