// The tree of the screens laid out on a board: each screen stands in one column by how deep it lies, as high
// As what stands there before it lets it, so no two screens or lines meet. A line leaves a
// Screen at its right side, turns at the middle of the gap, and enters the next screen at its left side.
import type { Place } from './map-of.ts';

/** The width of one screen on the board, in board units. */
const NODE_WIDTH = 236;
/** The height of one screen on the board, in board units; every screen has the same height. */
const NODE_HEIGHT = 46;
/** The ground between one column of screens and the next, in board units. */
const COLUMN_GAP = 72;
/** The ground between one row of screens and the next, in board units. */
const ROW_GAP = 7;
/** How round the corner of a line is, in board units. */
const CORNER = 10;

interface Point {
  readonly x: number;
  readonly y: number;
}

/** One screen in its place on the board. */
interface LaidNode {
  readonly place: Place;
  /** The board units of its left side. */
  readonly x: number;
  /** The board units of its top side. */
  readonly y: number;
  /** The id of the screen that opens it; none on a first screen. */
  readonly parentId: string | undefined;
}

/** The line from the screen that opens a screen to that screen, as the corners of its right angles. */
interface LaidEdge {
  readonly from: string;
  readonly to: string;
  readonly points: readonly Point[];
}

interface TreeLayout {
  readonly nodes: readonly LaidNode[];
  readonly edges: readonly LaidEdge[];
  /** The width of the whole tree in board units, without the ground around it. */
  readonly width: number;
  /** The height of the whole tree in board units, without the ground around it. */
  readonly height: number;
}

const middleOf = (node: LaidNode): Point => ({ x: node.x, y: node.y + NODE_HEIGHT / 2 });

const edgesOf = (nodes: readonly LaidNode[]): readonly LaidEdge[] => {
  const byId = new Map(nodes.map((node) => [node.place.screen.id, node]));
  const edges: LaidEdge[] = [];
  for (const node of nodes) {
    const parent = node.parentId === undefined ? undefined : byId.get(node.parentId);
    if (parent !== undefined) {
      const start: Point = { x: parent.x + NODE_WIDTH, y: middleOf(parent).y };
      const turnX = start.x + COLUMN_GAP / 2;
      const end: Point = { x: node.x, y: middleOf(node).y };
      const points = start.y === end.y ? [start, end] : [start, { x: turnX, y: start.y }, { x: turnX, y: end.y }, end];
      edges.push({ from: parent.place.screen.id, points, to: node.place.screen.id });
    }
  }
  return edges;
};

interface Lowered {
  readonly begin: number;
  readonly depth: number;
  readonly down: number;
}

/** Screens without screens below them stand beside what hangs below their neighbours, so the tree stays low. In each column
 *  a screen stands under the one before it, and what hangs below one screen ends before that of the next begins: so no line
    meets another. A screen stands midway between the first and the last screen below it. */
const layoutTree = (places: readonly Place[]): TreeLayout => {
  const nodes: LaidNode[] = [];
  /** The first free height of each column. */
  const free: number[] = [];
  /** Where the lines out of each column end. */
  const lined: number[] = [];
  const row = NODE_HEIGHT + ROW_GAP;
  /** Moves the nodes from one on, and what is taken of the columns beyond one, further down. */
  const lower = ({ begin, depth, down }: Lowered): void => {
    for (const [index, node] of nodes.entries()) {
      if (index >= begin) {
        nodes[index] = { ...node, y: node.y + down };
      }
    }
    for (const column of free.keys()) {
      if (column > depth) {
        free[column] = (free[column] ?? 0) + down;
        lined[column] = (lined[column] ?? 0) + down;
      }
    }
  };
  const placeOf = (place: Place, depth: number, parentId?: string): number => {
    const x = depth * (NODE_WIDTH + COLUMN_GAP);
    const least = free[depth] ?? 0;
    if (place.leads.length === 0) {
      free[depth] = least + row;
      nodes.push({ parentId, place, x, y: least });
      return least;
    }
    free[depth + 1] = Math.max(free[depth + 1] ?? 0, lined[depth] ?? 0);
    const begin = nodes.length;
    const tops = place.leads.map((lead) => placeOf(lead, depth + 1, place.screen.id));
    const middle = ((tops[0] ?? 0) + (tops.at(-1) ?? 0)) / 2;
    const down = Math.max(0, least - middle);
    lower({ begin, depth, down });
    const y = middle + down;
    free[depth] = y + row;
    lined[depth] = (tops.at(-1) ?? 0) + down + row;
    nodes.push({ parentId, place, x, y });
    return y;
  };
  for (const place of places) {
    placeOf(place, 0);
  }
  const width = nodes.length === 0 ? NODE_WIDTH : Math.max(...nodes.map((node) => node.x)) + NODE_WIDTH;
  const height = nodes.length === 0 ? NODE_HEIGHT : Math.max(...nodes.map((node) => node.y)) + NODE_HEIGHT;
  return { edges: edgesOf(nodes), height, nodes, width };
};

/** A line with round corners: out of its screen, down or up at the middle of the gap, and into the next screen. */
const edgePath = ({ points }: LaidEdge): string => {
  const [first, second, third] = points;
  const last = points.at(-1);
  if (first === undefined || second === undefined || last === undefined) {
    return '';
  }
  if (third === undefined) {
    return `M${first.x} ${first.y}H${last.x}`;
  }
  const down = Math.sign(last.y - first.y);
  const round = Math.min(CORNER, Math.abs(last.y - first.y) / 2);
  const turnX = second.x;
  const fromY = first.y + down * round;
  const toY = last.y - down * round;
  return `M${first.x} ${first.y}H${turnX - round}Q${turnX} ${first.y} ${turnX} ${fromY}V${toY}Q${turnX} ${last.y} ${turnX + round} ${last.y}H${last.x}`;
};

export { NODE_HEIGHT, NODE_WIDTH, edgePath, layoutTree };
export type { LaidEdge, LaidNode, Point, TreeLayout };
