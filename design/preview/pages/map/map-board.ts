// The whiteboard under the tree: drag the ground, magnify at the pointer, move with a plain wheel. Every move
// Is the one transform of the layer; nothing is laid out anew.
import type { RefObject } from 'preact';
import { useCallback, useEffect, useLayoutEffect, useRef } from 'preact/hooks';
import { fitView, panView, transformOf, zoomView } from './map-view.ts';
import type { BoardView, ViewPoint } from './map-view.ts';
import { ZOOM_STEP, watchKeys, watchPointers, watchWheel } from './map-hands.ts';

interface Board {
  readonly boardRef: RefObject<HTMLElement | null>;
  readonly further: () => void;
  readonly nearer: () => void;
  readonly showAll: () => void;
}

const useBoard = (isInteractive: boolean, width: number, height: number): Board => {
  const boardRef = useRef<HTMLElement>(null);
  const layerRef = useRef<SVGGElement>(null);
  const viewRef = useRef<BoardView>({ scale: 1, x: 0, y: 0 });
  const interactedRef = useRef(false);
  const apply = useCallback((next: BoardView): void => {
    viewRef.current = next;
    layerRef.current?.setAttribute('transform', transformOf(next));
  }, []);
  const panBy = useCallback(
    (byX: number, byY: number): void => {
      interactedRef.current = true;
      apply(panView(viewRef.current, byX, byY));
    },
    [apply],
  );
  const zoomAt = useCallback(
    (at: ViewPoint, by: number): void => {
      interactedRef.current = true;
      apply(zoomView(viewRef.current, at, by));
    },
    [apply],
  );
  const zoomCentre = useCallback(
    (by: number): void => {
      const board = boardRef.current;
      if (board === null) {
        return;
      }
      zoomAt({ x: board.clientWidth / 2, y: board.clientHeight / 2 }, by);
    },
    [zoomAt],
  );
  const showAll = useCallback((): void => {
    const board = boardRef.current;
    if (board === null) {
      return;
    }
    interactedRef.current = false;
    apply(fitView({ height: board.clientHeight, width: board.clientWidth }, width, height));
  }, [apply, height, width]);
  useLayoutEffect(() => {
    const board = boardRef.current;
    const layer = board?.querySelector('g');
    if (layer instanceof SVGGElement) {
      layerRef.current = layer;
    }
    showAll();
    const over = new AbortController();
    if (board === null || typeof ResizeObserver === 'undefined') {
      return (): void => {
        over.abort();
      };
    }
    const observer = new ResizeObserver(() => {
      if (!interactedRef.current) {
        showAll();
      }
    });
    observer.observe(board);
    return (): void => {
      over.abort();
      observer.disconnect();
    };
  }, [showAll]);
  useEffect(() => {
    const board = boardRef.current;
    const over = new AbortController();
    if (isInteractive && board !== null) {
      const ends = [
        watchPointers(board, panBy, zoomAt),
        watchWheel(board, panBy, zoomAt),
        watchKeys(board, { panBy, showAll, zoomCentre }),
      ];
      return (): void => {
        over.abort();
        for (const end of ends) {
          end();
        }
      };
    }
    return (): void => {
      over.abort();
    };
  }, [isInteractive, panBy, showAll, zoomAt, zoomCentre]);
  const nearer = useCallback((): void => {
    zoomCentre(ZOOM_STEP);
  }, [zoomCentre]);
  const further = useCallback((): void => {
    zoomCentre(1 / ZOOM_STEP);
  }, [zoomCentre]);
  return { boardRef, further, nearer, showAll };
};

export { useBoard };
