// One of the ways to show a resolution.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { Wish } from '#preview/screen/real-size/reckoned/showing.ts';

interface ScaleButtonProperties {
  readonly isPicked: boolean;
  readonly name: string;
  readonly onPick: (wish: Wish) => void;
  readonly says: string;
  readonly wish: Wish;
}

const ScaleButton = ({ isPicked, name, onPick, says, wish }: ScaleButtonProperties): JSX.Element => {
  const press = useCallback((): void => {
    onPick(wish);
  }, [onPick, wish]);
  return (
    <button aria-pressed={isPicked} onClick={press} title={says} type="button">
      {name}
    </button>
  );
};

export { ScaleButton };
