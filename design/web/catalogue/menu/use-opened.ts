// What is open in the menu of the preview: how it is opened, and the ways back to the first page.
import { useEffect, useMemo, useRef } from 'preact/hooks';
import { NOTHING } from '@scfa-design/preview/hear-shown';
import { partsOf } from '#catalogue/opened.ts';
import type { Opening } from '#catalogue/opened.ts';
import { nameOf, sectionOf, wayTo } from './ways.ts';

interface Opened {
  /** Opens a page; a skirmish begins in its room. */
  readonly choose: (page: string) => void;
  readonly goHome: () => void;
  /** The bar and all else are away, and the battle is seen alone. */
  readonly isWatching: boolean;
  /** Without it: the first page. */
  readonly open: string | undefined;
  /** Opens a section on its page used last. */
  readonly openSection: (section: string) => void;
  readonly watch: () => void;
}

/** The name of the battle that is seen alone. */
const BATTLE = 'battle';

/** A list or a field on the page took the Escape key for itself. */
const isTaken = ({
  defaultPrevented,
  isComposing,
  target,
}: Pick<KeyboardEvent, 'defaultPrevented' | 'isComposing' | 'target'>): boolean =>
  defaultPrevented ||
  isComposing ||
  document.querySelector(':popover-open') !== null ||
  (target instanceof HTMLInputElement && target.value !== '');

const useEscapeBack = (onBack: () => void): void => {
  useEffect(() => {
    const ended = new AbortController();
    addEventListener(
      'keydown',
      (event) => {
        if (event.key === 'Escape' && !isTaken(event)) {
          onBack();
        }
      },
      { signal: ended.signal },
    );
    return (): void => {
      ended.abort();
    };
  }, [onBack]);
};

/** The page of the menu that is open; a window alone lies over the first page. */
const pageIn = (opened: string): string | undefined => partsOf(opened).find((name) => nameOf(name) !== '');

const useOpened = ({ onOpened, opened }: Opening): Opened => {
  const open = pageIn(opened);
  const lastRef = useRef<Record<string, string>>({});
  useEffect(() => {
    if (open !== undefined) {
      lastRef.current[sectionOf(open)] = open;
    }
  }, [open]);
  const heard = useMemo(
    () => ({
      choose: wayTo(onOpened),
      goHome: (): void => {
        onOpened(NOTHING);
      },
      openSection: (section: string): void => {
        onOpened(lastRef.current[section] ?? section);
      },
      watch: (): void => {
        onOpened(BATTLE);
      },
    }),
    [onOpened],
  );
  useEscapeBack(heard.goHome);
  return { ...heard, isWatching: opened === BATTLE, open };
};

export { pageIn, useOpened };
export type { Opened };
