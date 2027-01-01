// ColourCell: one colour that can be taken for a place, small, so that all stand in few rows. A colour that another player has answers nothing.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { Swatch } from '#parts/components/selection/swatch/swatch.tsx';

type ColourName = NonNullable<SeatPanelProperties['colour']>;

interface Around {
  readonly chosen: boolean;
  readonly colour: ColourName;
  readonly disabled: boolean;
  readonly label: string;
  readonly onChoose: (colour: ColourName) => void;
}

const ColourCell = ({ chosen, colour, disabled, label, onChoose }: Around): JSX.Element => {
  const choose = useCallback((): void => {
    onChoose(colour);
  }, [colour, onChoose]);
  return <Swatch chosen={chosen} colour={colour} disabled={disabled} label={label} onChoose={choose} size="small" />;
};

export { ColourCell };
export type { ColourName };
