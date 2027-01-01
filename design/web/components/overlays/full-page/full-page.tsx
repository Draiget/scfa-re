// FullPage: a page over the whole screen of the room. Whoever places it gives the content, and lets nothing under it be pressed.
import type { JSX, VNode } from 'preact';
import { useCallback } from 'preact/hooks';
import { first } from '#generated/components/overlays/full-page.ts';
import type { FullPageProperties } from '#generated/components/overlays/full-page.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { useEscape } from '#parts/foundations/keys/use-escape.ts';
import { HeadLine } from '#parts/primitives/surfaces/head-line/head-line.tsx';
import { usePageKeys } from '#parts/foundations/keys/use-page-keys.ts';
import styles from './full-page.module.css';

interface Around extends FullPageProperties {
  /** The content. What is longer than its place scrolls inside itself. */
  readonly children?: VNode | readonly VNode[] | undefined;
  /** What answers the page, at its lower edge. */
  readonly foot?: VNode | undefined;
  /** It has gone back to what opened it: whoever placed it takes it away. No wish of the player, so the source names none. */
  readonly onLeft: () => void;
  /** What narrows or changes the content, in the row under the head. */
  readonly tools?: VNode | undefined;
}

const FullPage = ({
  children,
  foot,
  leaving = first.leaving,
  note,
  onClose,
  onLeft,
  title,
  tools,
}: Around): JSX.Element => {
  const frame = useEscape(onClose);
  const side = usePageKeys(frame);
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
      <header class={styles['head']}>
        <Button kind="quiet" label={texts['actions/back']} onActivate={onClose} sign="back" words="spoken" />
        <h1 class={styles['title']} title={title}>
          {title}
        </h1>
        {note !== undefined && (
          <span class={styles['note']} title={note}>
            {note}
          </span>
        )}
        <HeadLine />
      </header>
      {tools !== undefined && <div class={styles['tools']}>{tools}</div>}
      <div class={styles['body']}>{children}</div>
      {foot !== undefined && <footer class={styles['foot']}>{foot}</footer>}
    </section>
  );
};

export { FullPage };
