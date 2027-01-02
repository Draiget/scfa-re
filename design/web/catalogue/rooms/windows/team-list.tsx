// The list of the teams of one place over the demo room, beside the cell that was pressed.
// Choosing one changes the place in the roster and closes the list.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { Cell } from '#parts/widgets/dialogs/seat-panel/cell.tsx';
import type { PlaceListProps } from './place-list.ts';
import styles from './lists.module.css';

const TEAMS_LAST = 8;
/** From no team, which is 0. */
const TEAMS: readonly number[] = Array.from({ length: TEAMS_LAST + 1 }, (_none, team) => team);

const TeamListDemo = ({ act, onClose, seat }: PlaceListProps): JSX.Element => {
  const choose = useCallback(
    (team: number): void => {
      act({ kind: 'team', place: seat.place, team });
      onClose();
    },
    [act, onClose, seat.place],
  );
  const cells = TEAMS.map((one) => (
    <Cell
      chosen={one === (seat.team ?? 0)}
      key={one}
      label={one === 0 ? texts['players/no-team'] : filled(texts['players/team'], { team: one })}
      onChoose={choose}
      value={one}
    >
      {one === 0 ? texts['players/no-team-short'] : String(one)}
    </Cell>
  ));
  return (
    <Panel kind="floating" label={texts['players/team-caption']}>
      <div class={styles['row']}>{cells}</div>
    </Panel>
  );
};

export { TeamListDemo };
