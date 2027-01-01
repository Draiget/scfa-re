// A window over the whole screen of the preview. Nothing under it takes a key or a press. The Escape key is the window's own; a
// Press beside it closes it too.
import type { JSX, VNode } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import styles from './over-screen.module.css';
import { useKeysInside } from './use-keys-inside.ts';

interface Around {
  readonly children: VNode;
  /** Where it opens: in the middle, as a panel beside what was pressed, across a narrow screen below it, or as a sheet at the end of a flat screen. */
  readonly from?: 'across' | 'middle' | 'pressed' | 'sheet';
  /** A notice over the window. Under it nobody could press the button that takes back what the window did. */
  readonly notice?: VNode | undefined;
  readonly onClose: () => void;
}

const OverScreen = ({ children, from = 'middle', notice, onClose }: Around): JSX.Element => {
  const { layer, place } = useKeysInside();
  const cancel = useCallback(
    (event: Readonly<Event>): void => {
      event.preventDefault();
      onClose();
    },
    [onClose],
  );
  return (
    <dialog class={styles['frame']} data-from={from} onCancel={cancel} ref={layer}>
      <button
        aria-label={texts['menu-games/cancel']}
        class={styles['beside']}
        onClick={onClose}
        tabIndex={-1}
        type="button"
      />
      <div class={styles['window']} ref={place}>
        {children}
      </div>
      {notice}
    </dialog>
  );
};

export { OverScreen };
