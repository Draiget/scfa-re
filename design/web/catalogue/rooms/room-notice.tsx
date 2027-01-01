// The notice of the room over its foot. It goes by itself after its time, and while it can be taken back it stands longer.
import { Toast } from '#parts/components/feedback/toast/toast.tsx';
import type { JSX } from 'preact';
import { useCallback, useEffect } from 'preact/hooks';
import type { Roster, RosterAction } from './roster.ts';
import styles from './demo-room.module.css';

const UNDO_MS = 10_000;
const PLAIN_MS = 4000;

interface Around {
  readonly act: (action: RosterAction) => void;
  readonly notice: NonNullable<Roster['notice']>;
}

const RoomNotice = ({ act, notice }: Around): JSX.Element => {
  useEffect(() => {
    const timer = globalThis.setTimeout(
      () => {
        act({ kind: 'dismiss-notice' });
      },
      notice.undo ? UNDO_MS : PLAIN_MS,
    );
    return (): void => {
      globalThis.clearTimeout(timer);
    };
  }, [act, notice]);
  const undo = useCallback((): void => {
    act({ kind: 'undo' });
  }, [act]);
  return (
    <div class={styles['frame']}>
      <Toast onUndo={undo} text={notice.text} undo={notice.undo} />
    </div>
  );
};

export { RoomNotice };
