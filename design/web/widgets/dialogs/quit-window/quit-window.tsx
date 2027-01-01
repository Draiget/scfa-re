// QuitWindow: asks once before the game closes, and says where a room is open behind the menu.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/quit-window.ts';
import type { QuitWindowProperties } from '#generated/widgets/dialogs/quit-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import styles from './quit-window.module.css';

const QuitWindow = ({ inRoom = first.inRoom, onClose, onQuit }: QuitWindowProperties): JSX.Element => {
  const foot = useMemo(() => <Button kind="leave" label={texts['menu-games/exit']} onActivate={onQuit} />, [onQuit]);
  return (
    <Window
      className={styles['frame']}
      cancel={texts['menu-games/cancel']}
      foot={foot}
      onClose={onClose}
      sentence={inRoom ? texts['menu-games/you-leave-room'] : undefined}
      title={texts['menu-games/exit-question']}
    />
  );
};

export { QuitWindow };
