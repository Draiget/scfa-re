// The last step: the links to the others are made, and the room opens.
import type { JSX } from 'preact';
import { useEffect } from 'preact/hooks';
import { joinRoom, observeRoom } from '#catalogue/go-to.ts';
import { JoiningWindow } from '#parts/widgets/dialogs/joining-window/joining-window.tsx';
import type { ToJoin } from './step-of-joining.ts';

/** How long the links take, in milliseconds. */
const LINK_TIME = 1800;

const LinkingStep = ({ game, observing, onClose }: ToJoin): JSX.Element => {
  useEffect(() => {
    const timer = setTimeout(() => {
      onClose();
      (observing ? observeRoom : joinRoom)();
    }, LINK_TIME);
    return (): void => {
      clearTimeout(timer);
    };
  }, [observing, onClose]);
  return <JoiningWindow game={game.title} onBack={onClose} onObserve={onClose} onStop={onClose} />;
};

export { LinkingStep };
