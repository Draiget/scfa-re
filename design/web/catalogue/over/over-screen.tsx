// A window over the whole screen of the preview. Nothing under it takes a key or a press. The Escape key is the window's own; a
// Press beside it closes it too.
import type { JSX, VNode } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { OpensFromPlace } from './opens.ts';
import styles from './over-screen.module.css';
import { useKeysInside } from './use-keys-inside.ts';
import { useStand } from './use-stand.ts';

interface Around {
  readonly children: VNode;
  /** Where it opens: in the middle, as a panel beside what was pressed, across a narrow screen below it, or as a sheet at the end of a flat screen. */
  readonly from?: 'across' | 'middle' | 'pressed' | 'sheet';
  /** The place of the map that was pressed: the panel stands beside it, and what is used most stands at the pointer. */
  readonly mark?: number | undefined;
  /** A notice over the window. Under it nobody could press the button that takes back what the window did. */
  readonly notice?: VNode | undefined;
  readonly onClose: () => void;
}

const OverScreen = ({ children, from = 'middle', mark, notice, onClose }: Around): JSX.Element => {
  const { layer, place } = useKeysInside();
  const beside = from === 'across' || from === 'pressed';
  const { above, left, up } = useStand({ beside, mark });
  const opened = up ? 'up' : 'down';
  const cancel = useCallback(
    (event: Readonly<Event>): void => {
      event.preventDefault();
      onClose();
    },
    [onClose],
  );
  const window = (
    <div class={styles['window']} ref={place}>
      <OpensFromPlace.Provider value={mark === undefined ? undefined : opened}>{children}</OpensFromPlace.Provider>
    </div>
  );
  const line = [
    <svg aria-hidden="true" height="0" key="above" ref={above} width="0" />,
    <div class={styles['across']} key="line">
      <svg aria-hidden="true" height="0" ref={left} width="0" />
      {window}
    </div>,
  ];
  return (
    <dialog class={styles['frame']} data-from={from} onCancel={cancel} ref={layer}>
      <button
        aria-label={texts['menu-games/cancel']}
        class={styles['beside']}
        onClick={onClose}
        tabIndex={-1}
        type="button"
      />
      {beside ? <div class={styles['down']}>{line}</div> : window}
      {notice}
    </dialog>
  );
};

export { OverScreen };
