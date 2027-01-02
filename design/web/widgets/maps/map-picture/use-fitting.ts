// Which of its two pictures the map takes: the small one while the square, as far as it is magnified, asks for no more.
// The large one stays once it was needed, so that the land does not change as the map goes away again.
import type { RefObject } from 'preact';
import { useLayoutEffect, useRef, useState } from 'preact/hooks';

interface Given {
  readonly picture: string | undefined;
  /** How many times nearer the map is. */
  readonly scale: number;
  /** The same picture, as wide as the small ones are. */
  readonly smallPicture: string | undefined;
}

interface Fitting {
  /** Nothing until the square is measured. */
  readonly picture: string | undefined;
  /** On the element that is as large as the square. */
  readonly square: RefObject<SVGSVGElement | null>;
}

/** The width of the small pictures, in points of the screen. */
const SMALL = 640;

const useFitting = ({ picture, scale, smallPicture }: Given): Fitting => {
  const square = useRef<SVGSVGElement>(null);
  const [width, setWidth] = useState<number>();
  const [isLarge, setLarge] = useState(false);
  useLayoutEffect(() => {
    const element = square.current;
    const measure = (): void => {
      setWidth(Math.round(element?.getBoundingClientRect().width ?? 0));
    };
    const watching = new ResizeObserver(measure);
    if (element !== null) {
      measure();
      watching.observe(element);
    }
    return (): void => {
      watching.disconnect();
    };
  }, []);
  if (!isLarge && width !== undefined && width * scale * devicePixelRatio > SMALL) {
    setLarge(true);
  }
  const fitting = isLarge ? picture : (smallPicture ?? picture);
  return { picture: width === undefined ? undefined : fitting, square };
};

export { useFitting };
