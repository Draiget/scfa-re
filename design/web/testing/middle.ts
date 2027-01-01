// Where the middle of an element is, in its page.
interface Point {
  readonly x: number;
  readonly y: number;
}

const HALF = 0.5;

const middleOf = (element: Element): Point => {
  const { height, width, x, y } = element.getBoundingClientRect();
  return { x: x + width * HALF, y: y + height * HALF };
};

export { middleOf };
export type { Point };
