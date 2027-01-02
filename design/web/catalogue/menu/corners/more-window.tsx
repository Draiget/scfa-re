// What the bar of the menu has no room for: the notices, the seldom needed pages, the first page and the way out of the game.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { ASIDES } from '#catalogue/menu/ways.ts';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { filled } from '#parts/foundations/words/words.ts';
import type { Corners } from './use-corners.ts';

interface Around {
  readonly corners: Corners;
  /** Opens a page of the menu. */
  readonly onPage: (page: string) => void;
}

const MoreWindow = ({ corners, onPage }: Around): JSX.Element => {
  const { onClose, onNotices, onQuit, unread } = corners;
  const choices = useMemo(
    () => [
      {
        label: unread > 0 ? filled(texts['menu/new-notifications'], { count: unread }) : texts['menu/notifications'],
        value: 'notices',
      },
      ...ASIDES.map(({ label, value }) => ({ label, value })),
      { label: texts['menu/exit-game'], value: 'quit' },
    ],
    [unread],
  );
  const choose = useCallback(
    (value: string): void => {
      if (value === 'notices') {
        onNotices();
      } else if (value === 'quit') {
        onQuit();
      } else {
        onClose();
        onPage(value);
      }
    },
    [onClose, onNotices, onPage, onQuit],
  );
  return (
    <Window onClose={onClose} title={texts['actions/more']}>
      <ChoiceList choices={choices} label={texts['actions/more']} onChoose={choose} />
    </Window>
  );
};

export { MoreWindow };
