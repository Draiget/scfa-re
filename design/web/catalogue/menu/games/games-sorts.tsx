// The columns that the list of games can be sorted by, over it.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import type { Games } from './use-games.ts';
import { SORTS, isColumn } from './words-of-games.ts';

interface Around {
  readonly games: Games;
  readonly onClose: () => void;
}

const SORTED = 'Sort by';

const GamesSorts = ({ games, onClose }: Around): JSX.Element => {
  const { asked, sortBy } = games;
  const choices = useMemo(() => SORTS.map((sort) => ({ ...sort, chosen: sort.value === asked.by })), [asked.by]);
  const choose = useCallback(
    (value: string): void => {
      if (isColumn(value)) {
        sortBy(value);
      }
      onClose();
    },
    [onClose, sortBy],
  );
  return (
    <Window onClose={onClose} title={SORTED}>
      <ChoiceList choices={choices} label={SORTED} onChoose={choose} />
    </Window>
  );
};

export { GamesSorts };
