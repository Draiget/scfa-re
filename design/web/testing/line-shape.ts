// The shape of a line of the list: what has to be the same for all lines that stand below each other.
import { COLUMN_ORDER } from '#parts/primitives/grids/player-columns/column-order.ts';

interface Edges {
  readonly left: number;
  readonly right: number;
}

interface LineShape extends Edges {
  readonly borders: readonly string[];
  readonly columns: readonly Edges[];
  readonly corners: string;
  /** Where the mark of the place and the first word begin, so that nothing inside a column is pushed in either. */
  readonly contents: readonly number[];
  readonly height: number;
}

const edgesOf = (element: Element): Edges => {
  const { left, right } = element.getBoundingClientRect();
  return { left, right };
};

/** The grid that holds the columns, in a line or in the captions. */
const gridIn = (line: Element): Element => {
  const grid = line.matches('[data-room]') ? line : line.querySelector('[data-room]');
  if (grid === null) {
    throw new Error('the line has no columns');
  }
  return grid;
};

const columnsOf = (line: Element): readonly Edges[] => [...gridIn(line).children].map((column) => edgesOf(column));

const firstTextLeft = (within: Element): number => {
  const text = document.createTreeWalker(within, NodeFilter.SHOW_TEXT).nextNode();
  if (text === null) {
    throw new Error('no word stands there');
  }
  const range = document.createRange();
  range.selectNodeContents(text);
  return range.getBoundingClientRect().left;
};

const shapeOf = (line: Element): LineShape => {
  const { borderBottomWidth, borderLeftWidth, borderRadius, borderRightWidth, borderTopWidth } = getComputedStyle(line);
  const name = gridIn(line).children[COLUMN_ORDER.indexOf('name')];
  const mark = line.querySelector('[data-kind]');
  if (mark === null || name === undefined) {
    throw new Error('the line has no place or no name');
  }
  return {
    ...edgesOf(line),
    borders: [borderTopWidth, borderRightWidth, borderBottomWidth, borderLeftWidth],
    columns: columnsOf(line),
    contents: [edgesOf(mark).left, firstTextLeft(name)],
    corners: borderRadius,
    height: line.getBoundingClientRect().height,
  };
};

export { columnsOf, shapeOf };
export type { Edges, LineShape };
