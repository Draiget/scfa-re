// The picture on its canvas: which part of it is seen, and the hands that move it and change its scale.
import { useCallback, useEffect, useLayoutEffect, useState } from 'preact/hooks';
import { scaled } from '#preview/screen/real-size/reckoned/sizes.ts';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { watchDrag } from './drag.ts';
import { endOf } from './ends.ts';
import type { End } from './ends.ts';
import { watchHands } from './hands.ts';
import type { Turn } from './hands.ts';
import { latestOf } from './latest.ts';
import { CENTRE, held, isCut, moved, startOf, zoomed } from './middle.ts';
import type { Lying } from './middle.ts';
import { allowedScale } from './slide.ts';
import { watchSpace } from './space.ts';
import { toldIn } from './told.ts';
import type { Opened } from './told.ts';

interface Pictured extends Lying {
  /** It fills the window, so there is nothing to move or to scale. */
  readonly isFilled: boolean;
  /** Another name is another picture, which is seen from its middle again. */
  readonly name: string;
  readonly onOpen: (opened: Opened) => void;
  readonly onScale: (scale: number) => void;
  readonly scale: number;
}

interface Canvas {
  /** The space bar is held, and the picture can be taken hold of. */
  readonly isHeld: boolean;
  readonly isMovable: boolean;
  readonly start: Size;
}

interface Takers {
  /** The player went to another page from the one in the frame. */
  readonly open: (opened: Opened) => void;
  readonly hold: (isHeld: boolean) => void;
  /** The keyboard has gone from the viewer or from the page in the frame. */
  readonly leave: () => void;
  /** The point of the turn is told in parts of the picture. */
  readonly take: (turn: Turn) => void;
}

/** A point of the window in parts of the picture. */
const partAt = ({ across, down }: Size, canvas: HTMLElement): Size => {
  const { height, left, top, width } =
    canvas.querySelector('iframe')?.getBoundingClientRect() ?? new DOMRect(0, 0, 1, 1);
  return { across: (across - left) / width, down: (down - top) / height };
};

interface Heard {
  readonly data: unknown;
  readonly source: unknown;
}

/** What the page in the frame has heard, and nothing from any other page. */
const watchPage = (canvas: HTMLElement, { hold, leave, open, take }: Takers): End => {
  const hear = ({ data, source }: Heard): void => {
    const frame = canvas.querySelector('iframe');
    const told = source === frame?.contentWindow ? toldIn(data) : undefined;
    if (frame === null || told === undefined) {
      return;
    }
    if ('isHeld' in told) {
      hold(told.isHeld);
    } else if ('isLeft' in told) {
      leave();
    } else if ('opens' in told) {
      open(told.opens);
    } else {
      const { at } = told.turn;
      take({ ...told.turn, at: { across: at.across / frame.clientWidth, down: at.down / frame.clientHeight } });
    }
  };
  addEventListener('message', hear);
  return (): void => {
    removeEventListener('message', hear);
  };
};

/** Until the returned function is called. */
const watchAll = (canvas: HTMLElement, takers: Takers): End => {
  const { hold, leave, take } = takers;
  return endOf([
    watchPage(canvas, takers),
    watchHands(canvas, (turn) => {
      take({ ...turn, at: partAt(turn.at, canvas) });
    }),
    watchDrag(canvas, (by) => {
      take({ at: CENTRE, by: 1, moved: by });
    }),
    watchSpace({ hold, leave }),
  ]);
};

interface Drawn {
  readonly middle: Size;
  readonly pictured: Pictured;
}

/** Nothing where there is nothing to turn. */
const takenFrom = ({ middle, pictured }: Drawn, { at, by, moved: on }: Turn): Drawn | undefined => {
  if (pictured.isFilled || pictured.scale === 0) {
    return undefined;
  }
  const scale = by === 1 ? pictured.scale : allowedScale(pictured.scale * by);
  const grown = scale / pictured.scale;
  const size = scaled(pictured.size, grown);
  const next = { ...pictured, scale, size };
  return { middle: held(moved(zoomed(middle, at, grown), on, size), next), pictured: next };
};

/** `place` is on the box that is the canvas. */
const useCanvas = (pictured: Pictured, place: { readonly current: HTMLElement | null }): Canvas => {
  const { isFilled, name, room, size } = pictured;
  const [seen, setSeen] = useState({ middle: CENTRE, name });
  const [isHeld, setHeld] = useState(false);
  const middle = held(seen.name === name ? seen.middle : CENTRE, pictured);
  const [drawn] = useState(() => latestOf({ middle, pictured }));
  useLayoutEffect(() => {
    drawn.keep({ middle, pictured });
  });
  const take = useCallback(
    (turn: Turn): void => {
      const next = takenFrom(drawn.read(), turn);
      if (next === undefined) {
        return;
      }
      drawn.keep(next);
      setSeen({ middle: next.middle, name: next.pictured.name });
      if (turn.by !== 1) {
        next.pictured.onScale(next.pictured.scale);
      }
    },
    [drawn],
  );
  const { onOpen } = pictured;
  // From the one page to the other the key stays held, and the other one hears its end.
  const leave = useCallback((): void => {
    if (!document.hasFocus()) {
      setHeld(false);
    }
  }, []);
  useEffect(
    () => (place.current === null ? undefined : watchAll(place.current, { hold: setHeld, leave, open: onOpen, take })),
    [leave, onOpen, place, take],
  );
  return {
    isHeld: isHeld && !isFilled,
    isMovable: !isFilled && isCut({ room, size }),
    start: startOf(middle, { room, size }),
  };
};

export { useCanvas };
export type { Canvas };
