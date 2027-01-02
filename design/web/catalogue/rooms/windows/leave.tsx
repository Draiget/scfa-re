// Leave the room, asked once: this player hosts Draiget, M3RT1N99 and WinoGarcia, so the room closes for the three of them too.
import type { JSX } from 'preact';
import { Leave } from '#parts/widgets/dialogs/leave/leave.tsx';

interface Around {
  readonly onClose: () => void;
  readonly onLeave: () => void;
}

const LeaveInRoom = ({ onClose, onLeave }: Around): JSX.Element => (
  <Leave hosts onClose={onClose} onLeave={onLeave} others={3} />
);

export { LeaveInRoom };
