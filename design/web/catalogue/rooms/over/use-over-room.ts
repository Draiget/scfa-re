// Which page lies over the room of the preview, and there is only ever one: the one that the address names. One that it no longer
// Names stays until it has gone back to what opened it.
import { useCallback, useState } from 'preact/hooks';
import { NOTHING } from '@scfa-design/preview/hear-shown';
import { partsOf } from '#catalogue/opened.ts';
import type { Opening } from '#catalogue/opened.ts';

const PAGES = ['load', 'map', 'maps', 'mods', 'options', 'units'] as const;

type Page = (typeof PAGES)[number];

/** What a page over the room is given by whoever opened it. */
interface Way {
  readonly leaving: boolean;
  /** Called when the player goes back. */
  readonly onClose: () => void;
  /** Called when the page has gone. */
  readonly onLeft: () => void;
}

interface OverRoom {
  readonly open: (page: Page) => void;
  readonly page: Page | undefined;
  readonly way: Way;
}

const pageIn = (opened: string): Page | undefined => {
  const [name] = partsOf(opened);
  return PAGES.find((page) => page === name);
};

const useOverRoom = ({ onOpened, opened }: Opening): OverRoom => {
  const asked = pageIn(opened);
  const [drawn, setDrawn] = useState(asked);
  if (asked !== undefined && asked !== drawn) {
    setDrawn(asked);
  }
  const onClose = useCallback((): void => {
    onOpened(NOTHING);
  }, [onOpened]);
  const onLeft = useCallback((): void => {
    setDrawn(undefined);
  }, []);
  return { open: onOpened, page: asked ?? drawn, way: { leaving: asked === undefined, onClose, onLeft } };
};

export { useOverRoom };
export type { OverRoom, Page, Way };
