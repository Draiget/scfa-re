// The observers window over the demo room: who only looks on, and sending one away takes them out of the roster.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { ObserversWindow } from '#parts/widgets/dialogs/observers-window/observers-window.tsx';
import type { Observer } from '#parts/widgets/dialogs/observers-window/observers-window.tsx';
import type { RosterAction } from '#catalogue/rooms/roster-seats.ts';

interface ObserversDemoProps {
  readonly act: (action: RosterAction) => void;
  /** The player at this computer, while he only looks on. */
  readonly me?: Observer | undefined;
  readonly observers: readonly Observer[];
  readonly onClose: () => void;
  readonly own: boolean;
}

const ObserversDemo = ({ act, me, observers, onClose, own }: ObserversDemoProps): JSX.Element => {
  const remove = useCallback(
    (name: string): void => {
      act({ kind: 'remove-observer', name });
    },
    [act],
  );
  // Writing to an observer alone goes to the chat of the room, as the window closes here.
  const message = useCallback((): void => {
    onClose();
  }, [onClose]);
  const list = useMemo(() => (me === undefined ? observers : [me, ...observers]), [me, observers]);
  return <ObserversWindow observers={list} onClose={onClose} onMessage={message} onRemove={remove} own={own} />;
};

export { ObserversDemo };
