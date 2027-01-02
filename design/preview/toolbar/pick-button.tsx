// One of several buttons, lit while its answer is picked.
import type { JSX, VNode } from 'preact';
import { useCallback } from 'preact/hooks';
import type { Pick } from './pick.ts';

interface PickButtonProperties {
  readonly answer: string;
  readonly children: VNode | string;
  readonly choice: string;
  readonly isPicked: boolean;
  /** What a screen reader and the pointer find, where the button may show no word. */
  readonly name?: string;
  readonly onPick: Pick;
}

const PickButton = ({ answer, children, choice, isPicked, name, onPick }: PickButtonProperties): JSX.Element => {
  const press = useCallback((): void => {
    onPick(choice, answer);
  }, [answer, choice, onPick]);
  return (
    <button aria-label={name} aria-pressed={isPicked} onClick={press} title={name} type="button">
      {children}
    </button>
  );
};

export { PickButton };
