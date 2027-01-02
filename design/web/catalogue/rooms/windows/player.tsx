// The window about the player who was pressed in the list, as whoever looks sees him.
// What can be done with him is done to his place in the roster. The rest closes the window, as in the room.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { PlayerWindow } from '#parts/widgets/dialogs/player-window/player-window.tsx';
import type { Show } from '#catalogue/rooms/room-panels.tsx';
import type { RosterAction, Seat } from '#catalogue/rooms/roster-seats.ts';
import { DEFAULT_DEVIATION, KNOWN } from './player-facts.ts';

interface PlayerDemoProps {
  readonly act: (action: RosterAction) => void;
  readonly onClose: () => void;
  readonly onShow: Show;
  readonly seat: Seat;
  readonly still: boolean;
}

const PlayerDemo = ({ act, onClose, onShow, seat, still }: PlayerDemoProps): JSX.Element => {
  const known = KNOWN[seat.name ?? ''];
  const kick = useCallback((): void => {
    onShow({ kind: 'kick', place: seat.place });
  }, [onShow, seat.place]);
  const swap = useCallback((): void => {
    onShow({ kind: 'swap', place: seat.place });
  }, [onShow, seat.place]);
  const moveObservers = useCallback((): void => {
    act({ kind: 'move-observers', place: seat.place });
    onClose();
  }, [act, onClose, seat.place]);
  return (
    <PlayerWindow
      cpu={known?.cpu ?? 0}
      deviation={seat.deviation ?? known?.deviation ?? DEFAULT_DEVIATION}
      games={seat.games ?? known?.games ?? 0}
      mine={seat.holder === 'own'}
      name={seat.name ?? ''}
      onBonus={onClose}
      onClose={onClose}
      onFriend={onClose}
      onKick={kick}
      onMeasure={onClose}
      onMessage={onClose}
      onMoveObservers={moveObservers}
      onReconnect={onClose}
      onSwap={swap}
      ping={seat.ping}
      rating={seat.rating ?? 0}
      relay={seat.relay ?? false}
      slowest={known?.slowest ?? 0}
      speed={known?.speed ?? seat.speed ?? 'unknown'}
      still={still}
      usual={known?.usual ?? 0}
    />
  );
};

export { PlayerDemo };
