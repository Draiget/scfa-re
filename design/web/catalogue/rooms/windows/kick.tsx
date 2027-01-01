// The kick question over the demo room: typing the reason, and removing the player it names with it.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { KickWindow } from '#parts/widgets/dialogs/kick-window/kick-window.tsx';
import type { RosterAction } from '#catalogue/rooms/roster-seats.ts';

interface KickDemoProps {
  readonly act: (action: RosterAction) => void;
  readonly name: string;
  readonly onClose: () => void;
  readonly place: number;
}

const KickDemo = ({ act, name, onClose, place }: KickDemoProps): JSX.Element => {
  const [reason, setReason] = useState('');
  const onChange = useCallback((text: string): void => {
    setReason(text);
  }, []);
  const kick = useCallback((): void => {
    act({ kind: 'kick', place });
    onClose();
  }, [act, onClose, place]);
  return <KickWindow name={name} onChange={onChange} onClose={onClose} onKick={kick} value={reason} />;
};

export { KickDemo };
