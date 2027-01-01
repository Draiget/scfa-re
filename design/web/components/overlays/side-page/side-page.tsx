// SidePage: a page over one side of the screen. Whoever places it puts it in that side and gives the content.
import type { JSX, VNode } from 'preact';
import { useCallback } from 'preact/hooks';
import { first } from '#generated/components/overlays/side-page.ts';
import type { SidePageProperties } from '#generated/components/overlays/side-page.ts';
import { Title } from '#parts/components/data-display/title/title.tsx';
import { useEscape } from '#parts/foundations/keys/use-escape.ts';
import { usePageKeys } from '#parts/foundations/keys/use-page-keys.ts';
import styles from './side-page.module.css';

interface Around extends SidePageProperties {
  /** What belongs to the whole page, in its head. */
  readonly beside?: VNode | undefined;
  /** The content. What is longer than its place scrolls inside itself. */
  readonly children?: VNode | undefined;
  /** It is gone: whoever placed it takes it away. No wish of the player, so the source names none. */
  readonly onLeft: () => void;
  /** What narrows the content, in the row under the head. */
  readonly tools?: VNode | undefined;
}

const SidePage = ({
  beside,
  children,
  leaving = first.leaving,
  note,
  onClose,
  onLeft,
  title,
  tools,
}: Around): JSX.Element => {
  const frame = useEscape(onClose);
  usePageKeys(frame);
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
      class={styles['frame']}
      data-closes
      data-leaving={leaving || undefined}
      onAnimationEnd={onAnimationEnd}
      tabIndex={-1}
    >
      <div class={styles['top']}>
        <Title beside={beside} closable note={note} onClose={onClose} text={title} />
        {tools !== undefined && <div class={styles['tools']}>{tools}</div>}
      </div>
      <div class={styles['body']}>{children}</div>
    </section>
  );
};

export { SidePage };
