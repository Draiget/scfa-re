// A window in which one of a few names is chosen: the account that plays, or the server.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';

interface Around {
  readonly chosen: string;
  readonly names: readonly string[];
  readonly onChoose: (name: string) => void;
  readonly onClose: () => void;
  readonly title: string;
}

const OneOf = ({ chosen, names, onChoose, onClose, title }: Around): JSX.Element => {
  const choices = useMemo(
    () => names.map((name) => ({ chosen: name === chosen, label: name, value: name })),
    [chosen, names],
  );
  return (
    <Window onClose={onClose} title={title}>
      <ChoiceList choices={choices} label={title} onChoose={onChoose} />
    </Window>
  );
};

export { OneOf };
