// Leave: asks once before the room is left, and says that a host takes the room with him.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/leave.ts';
import type { LeaveProperties } from '#generated/widgets/dialogs/leave.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './leave.module.css';

const Leave = ({ hosts = first.hosts, onClose, onLeave, others }: LeaveProperties): JSX.Element => {
  const foot = useMemo(() => <Button kind="leave" label={texts['actions/leave']} onActivate={onLeave} />, [onLeave]);
  return (
    <Window
      className={styles['frame']}
      cancel={texts['leave/stay']}
      foot={foot}
      onClose={onClose}
      sentence={hosts ? filled(texts['leave/leave-hosts'], { others }) : texts['leave/leave-stays']}
      title={texts['leave/leave-title']}
    />
  );
};

export { Leave };
