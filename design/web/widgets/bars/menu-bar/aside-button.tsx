// AsideButton: one seldom needed action at the end of MenuBar, in words.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Button } from '#parts/components/actions/button/button.tsx';

interface Around {
  readonly chosen: boolean;
  readonly label: string;
  /** Called with the action that was chosen, so whoever placed the bar does it. */
  readonly onChoose: (value: string) => void;
  readonly value: string;
}

const AsideButton = ({ chosen, label, onChoose, value }: Around): JSX.Element => {
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return <Button kind="quiet" label={label} lit={chosen} onActivate={choose} />;
};

export { AsideButton };
