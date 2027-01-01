// How far the browser has zoomed the page, from the widths that it tells. No browser says it outright.
import { steps } from './steps.json';

interface Widths {
  /** Of the window, edges and bars of the browser with it. */
  readonly outer: number;
  /** Of the page in it, in page pixels. */
  readonly inner: number;
  /** How many pixels of the screen one page pixel has, with the zoom in it. */
  readonly ratio: number;
}

interface Zoom {
  readonly factor: number;
  /** False when something beside the page, such as a column of tabs, takes a part of the window. */
  readonly isSure: boolean;
}

const HUNDRED = 100;

/** Systems set the size of everything on a screen in quarters. */
const QUARTERS = 4;
/** What a ratio with few digits leaves out. */
const ROUNDED = 0.005;
/** The edges of a window beside the page. */
const EDGES = 0.04;

const isQuarter = (value: number): boolean => {
  const quarters = value * QUARTERS;
  return value >= 1 - ROUNDED && Math.abs(quarters - Math.round(quarters)) <= QUARTERS * ROUNDED * value;
};

const distance = (one: number, other: number): number => Math.abs(Math.log(one / other));

/** Of the steps that the ratio of pixels allows, the one that the two widths come nearest to. */
const zoomOf = ({ inner, outer, ratio }: Widths): Zoom => {
  const measured = outer > 0 && inner > 0 ? outer / inner : 1;
  const possible = steps.map((percent) => percent / HUNDRED).filter((step) => isQuarter(ratio / step));
  const [factor = 1] = possible.toSorted((one, other) => distance(one, measured) - distance(other, measured));
  return { factor, isSure: outer > 0 && distance(factor, measured) <= EDGES };
};

export { zoomOf };
export type { Widths, Zoom };
