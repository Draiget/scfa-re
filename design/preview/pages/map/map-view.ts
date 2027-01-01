// The view of the board: one translation and one scale over the whole tree. Moving and magnifying change only
// This view; no screen is laid out anew, so a screen that opens stays where it is under the pointer.

interface ViewPoint {
  readonly x: number;
  readonly y: number;
}

interface ViewSize {
  readonly height: number;
  readonly width: number;
}

/** What the map knows of its tree: its size, and how far down its first screen stands. */
interface Tree extends ViewSize {
  readonly start: number;
}

interface BoardView {
  readonly scale: number;
  readonly x: number;
  readonly y: number;
}

/** The smallest scale of the board, so that even five hundred screens can be taken in whole. */
const MIN_SCALE = 0.02;
/** The largest scale of the board. */
const MAX_SCALE = 6;
/** The ground kept free around the whole tree when it is shown whole, in screen pixels. */
const FIT_GAP = 24;

const clampScale = (scale: number): number => Math.min(Math.max(scale, MIN_SCALE), MAX_SCALE);

/** The whole tree centred in the board and fitted to it. */
const fitView = (board: ViewSize, width: number, height: number): BoardView => {
  if (board.width === 0 || board.height === 0 || width === 0 || height === 0) {
    return { scale: 1, x: 0, y: 0 };
  }
  const scale = clampScale(Math.min((board.width - FIT_GAP * 2) / width, (board.height - FIT_GAP * 2) / height));
  return { scale, x: (board.width - width * scale) / 2, y: (board.height - height * scale) / 2 };
};

/** Below this scale the names of the screens cannot be read. */
const READ_SCALE = 0.5;
/** The scale that a display begins with on which the whole tree would be too small to read. */
const START_SCALE = 0.8;

/** What is seen first: the whole tree, or on a small display its first screen, large enough to read. */
const startView = (board: ViewSize, tree: Tree): BoardView => {
  const whole = fitView(board, tree.width, tree.height);
  return whole.scale >= READ_SCALE
    ? whole
    : { scale: START_SCALE, x: FIT_GAP / 2, y: board.height / 2 - tree.start * START_SCALE };
};

/** The board moved by screen pixels, at the same scale. */
const panView = (view: BoardView, byX: number, byY: number): BoardView => ({
  scale: view.scale,
  x: view.x + byX,
  y: view.y + byY,
});

/** The board magnified by `by` around a point of the board in screen pixels; that point stays under the pointer. */
const zoomView = (view: BoardView, at: ViewPoint, by: number): BoardView => {
  const scale = clampScale(view.scale * by);
  const ratio = scale / view.scale;
  return { scale, x: at.x - (at.x - view.x) * ratio, y: at.y - (at.y - view.y) * ratio };
};

/** The one translation and scale of the whole tree, as the transform of its layer. */
const transformOf = (view: BoardView): string => `translate(${view.x} ${view.y}) scale(${view.scale})`;

export { fitView, panView, startView, transformOf, zoomView };
export type { Tree, BoardView, ViewPoint, ViewSize };
