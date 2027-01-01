// The fill window over the demo room: choosing an AI fills the open places and closes the window.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { FillWindow } from '#parts/widgets/dialogs/fill-window/fill-window.tsx';
import type { RosterAction } from '#catalogue/rooms/roster-seats.ts';
import { AIS } from './ais.ts';

interface FillDemoProps {
  readonly act: (action: RosterAction) => void;
  readonly onClose: () => void;
}

const FillDemo = ({ act, onClose }: FillDemoProps): JSX.Element => {
  const fill = useCallback(
    (name: string): void => {
      act({ kind: 'fill', name });
      onClose();
    },
    [act, onClose],
  );
  return <FillWindow ais={AIS} onClose={onClose} onFill={fill} />;
};

export { FillDemo };
