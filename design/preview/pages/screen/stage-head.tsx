// At the end of the bar of a screen: the button of the panel about it, and the way to the whole screen.
import type { JSX } from 'preact';
import { useCallback, useRef } from 'preact/hooks';
import { isWriting } from '#preview/search/is-writing.ts';
import type { Pick } from '#preview/toolbar/pick.ts';
import { useKey } from '#preview/use-key.ts';
import type { OnKey } from '#preview/use-key.ts';
import { ABOUT, CLOSED, OPEN } from './about-option.ts';
import { FullScreenButton } from './full-screen-button.tsx';

interface StageHeadProperties {
  /** The id of the panel. */
  readonly about: string;
  readonly isOpen: boolean;
  readonly onPick: Pick;
}

const NAME = 'About';
const KEY = 'i';
const SAYS = 'What this screen is for, what can be different on it, and where it leads. Key: I';

const StageHead = ({ about, isOpen, onPick }: StageHeadProperties): JSX.Element => {
  const turn = useCallback((): void => {
    onPick(ABOUT, isOpen ? CLOSED : OPEN);
  }, [isOpen, onPick]);
  const button = useRef<HTMLButtonElement>(null);
  const press = useCallback<OnKey>(
    (event) => {
      const isInside =
        event.target instanceof Node && document.querySelector(`#${about}`)?.contains(event.target) === true;
      const isClosing = isOpen && event.key === 'Escape' && (isInside || !isWriting(event));
      const isMeant = isClosing || (event.key.toLowerCase() === KEY && !isWriting(event));
      if (isMeant) {
        turn();
      }
      if (isMeant && isInside) {
        button.current?.focus();
      }
      return isMeant;
    },
    [about, isOpen, turn],
  );
  useKey(press);
  return (
    <div class="preview-stage-head">
      <button
        aria-controls={about}
        aria-expanded={isOpen}
        aria-keyshortcuts={KEY}
        class="preview-quiet"
        onClick={turn}
        ref={button}
        title={SAYS}
        type="button"
      >
        {NAME}
      </button>
      <FullScreenButton />
    </div>
  );
};

export { StageHead };
