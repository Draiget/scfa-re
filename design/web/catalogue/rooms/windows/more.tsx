// The ways of the room that have no button of their own on this screen, by name.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Way } from '#catalogue/rooms/more-ways.ts';
import type { Show } from '#catalogue/rooms/room-panels.tsx';

interface MoreProps {
  readonly onClose: () => void;
  readonly onShow: Show;
  readonly ways: readonly Way[];
}

const MoreInRoom = ({ onClose, onShow, ways }: MoreProps): JSX.Element => {
  const choices = useMemo(() => ways.map(({ label, note }, index) => ({ label, note, value: String(index) })), [ways]);
  const choose = useCallback(
    (value: string): void => {
      const { onPress, opens } = ways[Number(value)] ?? {};
      if (opens !== undefined) {
        onShow(opens);
        return;
      }
      onClose();
      onPress?.();
    },
    [onClose, onShow, ways],
  );
  return (
    <Window kind="beside" onClose={onClose} title={texts['actions/more']}>
      <ChoiceList choices={choices} label={texts['actions/more']} onChoose={choose} />
    </Window>
  );
};

export { MoreInRoom };
