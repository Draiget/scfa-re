// The notices of the menu, each with what can be done about it.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { joinRoom } from '#catalogue/go-to.ts';
import { BellList } from '#parts/widgets/lists/bell-list/bell-list.tsx';
import type { Corners } from './use-corners.ts';
import { NOTICES } from './words-of-corners.ts';

interface Around {
  readonly corners: Corners;
  /** Opens a page of the menu. */
  readonly onPage: (page: string) => void;
}

const NoticesWindow = ({ corners: { onClose }, onPage }: Around): JSX.Element => {
  const act = useCallback(
    (value: string): void => {
      onClose();
      if (value === 'invited') {
        joinRoom();
      } else {
        onPage('changelog');
      }
    },
    [onClose, onPage],
  );
  return <BellList notes={NOTICES} onAction={act} onClose={onClose} />;
};

export { NoticesWindow };
