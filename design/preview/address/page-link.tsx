// A link to another page of the viewer. A plain press opens it without loading anything anew; every other press is left to
// The browser, so that a new tab or window still opens as people are used to.
import type { JSX, VNode } from 'preact';
import { useCallback, useContext } from 'preact/hooks';
import { WaysOfViewer } from './ways.ts';

interface KeyPress {
  readonly currentTarget: Element;
  readonly key: string;
  readonly preventDefault: () => void;
}

interface PageLinkProperties {
  readonly children: VNode | string | readonly (VNode | undefined)[];
  readonly class?: string;
  /** Its page is the one that is shown. */
  readonly isOpen?: boolean;
  /** What a screen reader says, where the words alone say too little. */
  readonly label?: string;
  /** A row of the list takes its keys with it, which reach every such row. */
  readonly onKeyDown?: (press: KeyPress) => void;
  readonly path: string;
}

type Press = Pick<MouseEvent, 'altKey' | 'button' | 'ctrlKey' | 'metaKey' | 'preventDefault' | 'shiftKey'>;

const isPlain = ({ altKey, button, ctrlKey, metaKey, shiftKey }: Press): boolean =>
  button === 0 && !altKey && !ctrlKey && !metaKey && !shiftKey;

const PageLink = ({
  children,
  class: look,
  isOpen = false,
  label,
  onKeyDown,
  path,
}: PageLinkProperties): JSX.Element => {
  const { go, hrefOf } = useContext(WaysOfViewer);
  const href = hrefOf(path);
  const press = useCallback(
    (event: Press): void => {
      if (isPlain(event)) {
        event.preventDefault();
        go(new URL(href, document.baseURI).href);
      }
    },
    [go, href],
  );
  return (
    <a
      aria-current={isOpen ? 'page' : undefined}
      aria-label={label}
      class={look}
      data-row={onKeyDown !== undefined || undefined}
      href={href}
      onClick={press}
      onKeyDown={onKeyDown}
    >
      {children}
    </a>
  );
};

export { PageLink };
export type { KeyPress };
