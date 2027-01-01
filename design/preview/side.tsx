// The left side: the pages of the area that is open. Opened by its button it has the keyboard, and Escape closes it again.
import type { JSX } from 'preact';
import { useCallback, useEffect, useRef } from 'preact/hooks';
import type { Listed } from './list/blocks.ts';
import { CloseList } from './list/close-list.tsx';
import { PageList } from './list/page-list.tsx';
import { useKey } from './use-key.ts';
import type { OnKey } from './use-key.ts';

interface SideProperties {
  /** The name of the area whose pages it holds. */
  readonly area: string | undefined;
  readonly id: string;
  /** Somebody has just opened it. */
  readonly isAsked: boolean;
  readonly isOpen: boolean;
  readonly listed: Listed;
  readonly onClose: () => void;
}

const Side = ({ area, id, isAsked, isOpen, listed: { blocks, marked }, onClose }: SideProperties): JSX.Element => {
  const side = useRef<HTMLElement>(null);
  const close = useCallback<OnKey>(
    ({ key }) => {
      const isClosed = isAsked && key === 'Escape';
      if (isClosed) {
        onClose();
        document.querySelector<HTMLElement>(`[aria-controls="${id}"]`)?.focus();
      }
      return isClosed;
    },
    [id, isAsked, onClose],
  );
  useKey(close);
  useEffect(() => {
    if (isAsked) {
      const row = (which: string): HTMLElement | null | undefined => side.current?.querySelector<HTMLElement>(which);
      (row('[aria-current]') ?? row('[data-row]'))?.focus();
    }
  }, [isAsked]);
  return (
    <aside class="preview-side" hidden={!isOpen} id={id} ref={side}>
      <header class="preview-side-head">
        <strong>{area}</strong>
        <CloseList onClose={onClose} />
      </header>
      <PageList blocks={blocks} marked={marked} />
    </aside>
  );
};

export { Side };
