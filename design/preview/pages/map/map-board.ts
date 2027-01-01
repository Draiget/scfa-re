// The whiteboard under the tree: drag the ground, magnify at the pointer, move with a plain wheel. Every move
// Is the one transform of the layer; nothing is laid out anew.
import type { RefObject } from 'preact';
import { useCallback, useEffect, useLayoutEffect, useRef } from 'preact/hooks';
import { fitView, panView, startView, transformOf, zoomView } from './map-view.ts';
import type { BoardView, Tree, ViewPoint } from './map-view.ts';
import { ZOOM_STEP, watchKeys, watchPointers, watchWheel } from './map-hands.ts';

interface Board {
  readonly boardRef: RefObject<HTMLElement | null>;
  readonly further: () => void;
  readonly nearer: () => void;
  readonly showAll: () => void;
}

const useBoard = (isInteractive: boolean, { height, start, width }: Tree): Board => {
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
    interactedRef.current = true;
    apply(fitView({ height: board.clientHeight, width: board.clientWidth }, width, height));
  }, [apply, height, width]);
  const begin = useCallback((): void => {
    const board = boardRef.current;
    if (board === null) {
      return;
    }
    const size = { height: board.clientHeight, width: board.clientWidth };
    apply(isInteractive ? startView(size, { height, start, width }) : fitView(size, width, height));
  }, [apply, height, isInteractive, start, width]);
  useLayoutEffect(() => {
    const board = boardRef.current;
    const layer = board?.querySelector('g');
    if (layer instanceof SVGGElement) {
      layerRef.current = layer;
    }
    begin();
    const over = new AbortController();
    if (board === null || typeof ResizeObserver === 'undefined') {
      return (): void => {
        over.abort();
      };
    }
    const observer = new ResizeObserver(() => {
      if (!interactedRef.current) {
        begin();
      }
    });
    observer.observe(board);
    return (): void => {
      over.abort();
      observer.disconnect();
    };
  }, [begin]);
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
