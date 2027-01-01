// The way out of the game, asked first. Here the game would close; the preview only closes the question.
import type { JSX } from 'preact';
import { QuitWindow } from '#parts/widgets/dialogs/quit-window/quit-window.tsx';
import type { Corners } from './use-corners.ts';

interface Around {
  readonly corners: Corners;
  /** A room stands open behind the menu. */
  readonly inRoom: boolean;
}

const WayOut = ({ corners: { onClose }, inRoom }: Around): JSX.Element => (
  <QuitWindow inRoom={inRoom} onClose={onClose} onQuit={onClose} />
);

export { WayOut };
