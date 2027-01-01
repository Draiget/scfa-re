// How much room there is for a screen, measured: now, and on the whole screen of the viewer, where the browser gives it.
import type { RefObject } from 'preact';
import { useLayoutEffect, useRef, useState } from 'preact/hooks';
import type { Rooms } from '#preview/screen/real-size/reckoned/showing.ts';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';

interface Measured {
  /** On the box that leaves the room. */
  readonly room: RefObject<HTMLDivElement | null>;
  readonly rooms: Rooms;
}

const NONE: Size = { across: 0, down: 0 };

const useRooms = (screen: Size): Measured => {
  const room = useRef<HTMLDivElement>(null);
  const [here, setHere] = useState(NONE);
  useLayoutEffect(() => {
    const watch = new ResizeObserver(([entry]) => {
      setHere({ across: entry?.contentRect.width ?? 0, down: entry?.contentRect.height ?? 0 });
    });
    if (room.current !== null) {
      watch.observe(room.current);
    }
    return (): void => {
      watch.disconnect();
    };
  }, []);
  return { room, rooms: { here, whole: document.fullscreenEnabled ? screen : here } };
};

export { useRooms };
