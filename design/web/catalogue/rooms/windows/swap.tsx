// Move or swap: the places this player can go to, each named, over the demo room.
// Choosing one moves him there. Where somebody has the other place, the two swap.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import type { Choice } from '#parts/components/selection/choice-list/choice-item.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { RosterAction, Seat } from '#catalogue/rooms/roster-seats.ts';

interface SwapDemoProps {
  readonly act: (action: RosterAction) => void;
  readonly onClose: () => void;
  readonly place: number;
  readonly seats: readonly Seat[];
}

const SwapDemo = ({ act, onClose, place, seats }: SwapDemoProps): JSX.Element => {
  const seat = seats.find((one) => one.place === place);
  const name = seat?.name ?? '';
  const choices: readonly Choice[] = useMemo(
    () =>
      seats
        .filter((one) => one.place !== place && one.kind !== 'closed')
        .map((one) => ({
          label:
            one.kind === 'taken'
              ? `${String(one.place)} ${one.name ?? ''}`
              : `${String(one.place)} ${texts['players/open']}`,
          value: String(one.place),
        })),
    [place, seats],
  );
  const choose = useCallback(
    (value: string): void => {
      act({ kind: 'swap', one: place, two: Number(value) });
      onClose();
    },
    [act, onClose, place],
  );
  return (
    <Window kind="beside" onClose={onClose} title={texts['players/swap-places']}>
      <ChoiceList choices={choices} label={name} onChoose={choose} width="pairs" />
    </Window>
  );
};

export { SwapDemo };
