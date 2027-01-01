// FullPage: a page over the whole screen of the room. Whoever places it gives the content, and lets nothing under it be pressed.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { first } from '#generated/components/overlays/full-page.ts';
import type { FullPageProperties } from '#generated/components/overlays/full-page.ts';
import { useArrowKeys } from '#parts/foundations/keys/use-arrow-keys.ts';
import { useEscape } from '#parts/foundations/keys/use-escape.ts';
import { PageSheet } from './page-sheet.tsx';
import type { Sheet } from './page-sheet.tsx';
import { usePageKeys } from '#parts/foundations/keys/use-page-keys.ts';
import styles from './full-page.module.css';

interface Around extends FullPageProperties, Omit<Sheet, 'low'> {
  /** It has gone back to what opened it: whoever placed it takes it away. No wish of the player, so the source names none. */
  readonly onLeft: () => void;
}

const FullPage = ({
  children,
  foot,
  leaving = first.leaving,
  low = first.low,
  note,
  onClose,
  onLeft,
  title,
  tools,
}: Around): JSX.Element => {
  const frame = useEscape(onClose);
  const side = usePageKeys(frame);
  useArrowKeys(frame);
  const onAnimationEnd = useCallback(
    (event: Readonly<AnimationEvent>): void => {
      if (leaving && event.target === frame.current) {
        onLeft();
      }
    },
    [frame, leaving, onLeft],
  );
  return (
    <section
      ref={frame}
      aria-label={title}
      class={`${styles['frame'] ?? ''}${side === 'start' ? ` ${styles['starting'] ?? ''}` : ''}`}
      data-closes
      data-leaving={leaving || undefined}
      onAnimationEnd={onAnimationEnd}
      tabIndex={-1}
    >
      <PageSheet foot={foot} low={low} note={note} onClose={onClose} title={title} tools={tools}>
        {children}
      </PageSheet>
    </section>
  );
};

export { FullPage };
