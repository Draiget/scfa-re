// The list of the factions of one place over the demo room, beside the cell that was pressed.
// Choosing one changes the place in the roster and closes the list.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { Cell } from '#parts/widgets/dialogs/seat-panel/cell.tsx';
import type { Seat } from '#catalogue/rooms/roster-seats.ts';
import type { PlaceListProps } from './place-list.ts';
import styles from './lists.module.css';

type FactionName = NonNullable<Seat['faction']>;

const FACTIONS = ['uef', 'aeon', 'cybran', 'seraphim', undefined] as const;

const FactionListDemo = ({ act, onClose, seat }: PlaceListProps): JSX.Element => {
  const choose = useCallback(
    (faction: FactionName | undefined): void => {
      act({ faction, kind: 'faction', place: seat.place });
      onClose();
    },
    [act, onClose, seat.place],
  );
  const cells = FACTIONS.map((one) => (
    <Cell
      chosen={one === seat.faction}
      key={one ?? 'random'}
      label={texts[`factions/${one ?? 'random'}`]}
      onChoose={choose}
      value={one}
    >
      <FactionSign faction={one} />
    </Cell>
  ));
  return (
    <Panel kind="floating" label={texts['places/faction']}>
      <div class={styles['row']}>{cells}</div>
    </Panel>
  );
};

export { FactionListDemo };
