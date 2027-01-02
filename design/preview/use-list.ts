// When the list at the left is in view. Beside a text it stands open, beside a screen it is folded away until
// Somebody opens it, and again on the next one. On a narrow window it lies over the page while somebody asks for it.
import { useCallback, useMemo, useState } from 'preact/hooks';
import type { Area } from './areas/areas.ts';
import { listFor } from './list/blocks.ts';
import type { Listed } from './list/blocks.ts';
import type { Entry } from './list/entries.ts';
import { NARROW, useMedia } from './use-media.ts';

interface ListOfPages {
  readonly listed: Listed;
  readonly isOpen: boolean;
  /** Somebody has just opened it, and wants to go on in it. */
  readonly isAsked: boolean;
  /** Another page is opened. */
  readonly onLeave: () => void;
  readonly onTurn: () => void;
}

interface Where {
  readonly areas: readonly Area[];
  readonly trail: readonly Entry[];
}

type Beside = 'over' | 'screen' | 'text';

const useList = (isScreen: boolean, { areas, trail }: Where): ListOfPages => {
  const besideWide = isScreen ? 'screen' : 'text';
  const beside: Beside = useMedia(NARROW) ? 'over' : besideWide;
  const [open, setOpen] = useState<Readonly<Record<Beside, boolean>>>({ over: false, screen: false, text: true });
  const [isAsked, setAsked] = useState(false);
  const isOpen = open[beside];
  const onTurn = useCallback((): void => {
    setOpen((before) => ({ ...before, [beside]: !isOpen }));
    setAsked(!isOpen);
  }, [beside, isOpen]);
  const onLeave = useCallback((): void => {
    setOpen((before) => ({ ...before, over: false, screen: false }));
    setAsked(false);
  }, []);
  const hasAreas = isScreen && beside === 'over';
  const listed = useMemo(() => listFor(areas, trail, hasAreas), [areas, hasAreas, trail]);
  return { isAsked, isOpen, listed, onLeave, onTurn };
};

export { useList };
