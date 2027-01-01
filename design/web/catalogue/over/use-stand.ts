// Puts the panel beside what was pressed, before it is seen, and again whenever the panel or the screen changes its size.
import type { RefObject } from 'preact';
import { useLayoutEffect, useRef, useState } from 'preact/hooks';
import { pointOf, wayOf } from './beside-press.ts';
import type { Box, Meeting, Way } from './beside-press.ts';
import { giveKeys } from './use-keys-inside.ts';
import { pressedLast } from './pressed.ts';

interface Standing {
  /** Whether it stands beside what was pressed at all. */
  readonly beside: boolean;
  /** The place of the map that was pressed. */
  readonly mark: number | undefined;
}

interface Stands {
  /** An empty piece that is as high as what lies above the panel. */
  readonly above: RefObject<SVGSVGElement | null>;
  /** An empty piece that is as wide as what lies to the left of the panel, which comes right after it. */
  readonly left: RefObject<SVGSVGElement | null>;
  /** Whether the panel opened upwards from a place of the map. */
  readonly up: boolean;
}

/** As much of an element as is read here. */
type Measured = Readonly<Pick<Element, 'getBoundingClientRect'>>;
type Searched = Measured & Readonly<Pick<Element, 'querySelector'>>;

interface Chosen {
  readonly near: number;
  readonly way: Way;
}

const boxOf = (element: Measured): Box => {
  const { height, left, top, width } = element.getBoundingClientRect();
  return { high: height, left, top, wide: width };
};

const markOf = (mark: number | undefined): Element | undefined =>
  mark === undefined ? undefined : (document.querySelector(`button[data-place="${String(mark)}"]`) ?? undefined);

/** How far the middle of the part that is used most stands below the upper edge of the panel. */
const nearOf = (holder: Searched): number => {
  const row = holder.querySelector('[data-nearest] button') ?? holder.querySelector('section > *');
  if (row === null) {
    return 0;
  }
  const { high, top } = boxOf(row);
  return top + high / 2 - boxOf(holder).top;
};

/** Where what was pressed, the panel and the screen stand now. Nothing was pressed: there is nothing to stand beside. */
const meetingOf = (holder: Searched, mark: Measured | undefined): Meeting | undefined => {
  const pressed = pressedLast();
  const beside = mark ?? pressed?.button;
  return (
    beside && {
      across: pressed?.across,
      at: boxOf(beside),
      near: nearOf(holder),
      onMap: mark !== undefined,
      panel: boxOf(holder),
      screen: { high: innerHeight, wide: innerWidth },
    }
  );
};

const nothing = (): void => {
  // Nothing stands beside what was pressed, so nothing is to be stopped.
};

const useStand = ({ beside, mark }: Standing): Stands => {
  const above = useRef<SVGSVGElement>(null);
  const left = useRef<SVGSVGElement>(null);
  const [up, setUp] = useState(false);
  useLayoutEffect(() => {
    const holder = left.current?.nextElementSibling;
    const pressed = markOf(mark);
    const first = holder && beside ? meetingOf(holder, pressed) : undefined;
    if (!holder || first === undefined) {
      return nothing;
    }
    // It opens one way, and keeps it: nothing jumps while the panel is used.
    const chosen: Chosen = { near: first.near, way: wayOf(first) };
    const stand = (): void => {
      const now = meetingOf(holder, pressed);
      if (now) {
        const point = pointOf({ ...now, near: chosen.near }, chosen.way);
        left.current?.setAttribute('width', String(point.left));
        above.current?.setAttribute('height', String(point.top));
      }
    };
    stand();
    setUp(pressed !== undefined && chosen.way.up);
    const sizes = new ResizeObserver(stand);
    sizes.observe(holder);
    window.addEventListener('resize', stand);
    return (): void => {
      sizes.disconnect();
      window.removeEventListener('resize', stand);
    };
  }, [beside, mark]);
  // Parts that changed their order have lost the keys.
  useLayoutEffect(() => {
    if (up) {
      giveKeys(left.current?.nextElementSibling);
    }
  }, [up]);
  return { above, left, up };
};

export { useStand };
