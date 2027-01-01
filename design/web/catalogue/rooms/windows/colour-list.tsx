// The list of the colours of one place over the demo room, beside the cell that was pressed.
// Choosing one changes the place in the roster and closes the list. The colour already chosen closes it unanswered.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { choices, filled, texts } from '#parts/foundations/tokens/tokens.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { ColourCell } from '#parts/widgets/dialogs/seat-panel/colour-cell.tsx';
import type { ColourName } from '#parts/widgets/dialogs/seat-panel/colour-cell.tsx';
import type { PlaceListProps } from './place-list.ts';
import styles from '#parts/widgets/dialogs/seat-panel/seat-panel.module.css';
import lists from './lists.module.css';

const ColourListDemo = ({ act, onClose, seat, seats }: PlaceListProps): JSX.Element => {
  const used = useMemo(
    () =>
      seats
        .filter((one) => one.kind === 'taken' && one.place !== seat.place && one.colour !== undefined)
        .map((one) => one.colour ?? 'white'),
    [seat.place, seats],
  );
  const choose = useCallback(
    (colour: ColourName): void => {
      if (colour === seat.colour) {
        onClose();
        return;
      }
      act({ colour, kind: 'colour', place: seat.place });
      onClose();
    },
    [act, onClose, seat.colour, seat.place],
  );
  const cells = choices.player.map((one, index) => (
    <ColourCell
      chosen={seat.colour === one}
      colour={one}
      disabled={used.includes(one)}
      key={one}
      label={filled(texts['players/colour-to-choose'], { colour: index + 1 })}
      onChoose={choose}
    />
  ));
  return (
    <div class={lists['colours']}>
      <Panel kind="floating" label={texts['places/colour']}>
        <div class={styles['colours']}>{cells}</div>
      </Panel>
    </div>
  );
};

export { ColourListDemo };
