// ChatLog: the lines of the talk, in a box that scrolls, with the button back to the newest lines.
import type { ComponentChild, JSX } from 'preact';
import { useCallback, useLayoutEffect, useRef } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './chat-box.module.css';

// A browser rounds a scroll to whole pixels, so less than this below the fold is still the newest line.
const AT_END = 8;

type Piece = ComponentChild;

/** What of a scroll is asked for. */
interface Scrolled {
  readonly currentTarget: {
    readonly clientHeight: number;
    readonly scrollHeight: number;
    readonly scrollTop: number;
  };
}

const isAtEnd = ({ clientHeight, scrollHeight, scrollTop }: Scrolled['currentTarget']): boolean =>
  scrollHeight - scrollTop - clientHeight < AT_END;

const toEnd = (place: HTMLElement): void => {
  place.scrollTop = place.scrollHeight;
};

interface Around {
  /** The newest lines are in view, so a line that comes stands at the bottom. */
  readonly atEnd: boolean;
  readonly children?: Piece | readonly Piece[];
  /** What the box is, over its lines and for a screen reader. */
  readonly label: string;
  /** The player wants to be back at the newest lines. */
  readonly onNewest: () => void;
  /** Called with whether the newest lines are in view, as the reader scrolls. */
  readonly onScrolled: (atEnd: boolean) => void;
}

const ChatLog = ({ atEnd, children, label, onNewest, onScrolled }: Around): JSX.Element => {
  const log = useRef<HTMLDivElement>(null);
  useLayoutEffect(() => {
    const place = log.current;
    if (atEnd && place !== null) {
      toEnd(place);
    }
  }, [atEnd, children]);
  const scrolled = useCallback(
    ({ currentTarget }: Scrolled): void => {
      onScrolled(isAtEnd(currentTarget));
    },
    [onScrolled],
  );
  const toNewest = useCallback((): void => {
    onScrolled(true);
    onNewest();
  }, [onNewest, onScrolled]);
  return (
    <>
      <div class={styles['lines']}>
        <div aria-label={label} class={styles['log']} onScroll={scrolled} ref={log} role="log">
          {children}
        </div>
      </div>
      <span class={atEnd ? styles['newest'] : `${styles['newest']} ${styles['shown']}`}>
        <Button label={texts['players/newest-messages']} onActivate={toNewest} size="small" />
      </span>
    </>
  );
};

export { ChatLog };
