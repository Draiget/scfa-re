// The whiteboard that fills all below the bar: no scrolling and no scroll bar, the whole tree fitted at first.
import type { JSX, VNode } from 'preact';
import { useBoard } from './map-board.ts';
import { MapControls } from './map-controls.tsx';

const BOARD_LABEL = 'Screen map board';

interface MapBoardViewProperties {
  readonly children?: VNode | undefined;
  readonly height: number;
  readonly interactive: boolean;
  /** How far down the first screen stands, which a small display begins with. */
  readonly start: number;
  readonly width: number;
}

const MapBoardView = ({ children, height, interactive, start, width }: MapBoardViewProperties): JSX.Element => {
  const board = useBoard(interactive, { height, start, width });
  return (
    <section
      aria-label={BOARD_LABEL}
      class="preview-map-board"
      ref={board.boardRef}
      tabIndex={interactive ? -1 : undefined}
    >
      <svg class="preview-map-svg">{children}</svg>
      {interactive ? <MapControls further={board.further} nearer={board.nearer} showAll={board.showAll} /> : undefined}
    </section>
  );
};

export { MapBoardView };
