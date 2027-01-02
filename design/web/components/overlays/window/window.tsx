// Window: a question or a large window over the page. Whoever places it puts it where it belongs; its size is the kind's.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/components/overlays/window.ts';
import type { WindowProperties } from '#generated/components/overlays/window.ts';
import { Plating } from '#parts/primitives/surfaces/plating/plating.tsx';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Title } from '#parts/components/data-display/title/title.tsx';
import { useEscape } from '#parts/foundations/keys/use-escape.ts';
import styles from './window.module.css';

type Piece = VNode | boolean | string | undefined;

interface Around extends WindowProperties {
  /** Added by whoever placed it over the frame, such as the shared height of the joining steps. */
  readonly className?: string | undefined;
  readonly children?: Piece | readonly Piece[];
  /** The other buttons that answer the window. They stand at the foot, after the one that closes it. */
  readonly foot?: VNode | undefined;
}

const Window = ({
  cancel,
  children,
  className,
  foot,
  kind = first.kind,
  leaving = first.leaving,
  note,
  onClose,
  sentence,
  title,
}: Around): JSX.Element => {
  const frame = useEscape(onClose);
  const isAnswered = cancel !== undefined || foot !== undefined || note !== undefined;
  return (
    <section
      ref={frame}
      aria-label={title}
      class={`${styles['frame']} ${className ?? ''}`}
      data-closes
      data-kind={kind}
      data-leaving={leaving || undefined}
    >
      <Plating />
      <span aria-hidden="true" class={styles['start']} />
      <span aria-hidden="true" class={styles['end']} />
      <Title closable onClose={onClose} text={title} />
      {sentence !== undefined && (
        <p class={styles['sentence']} title={sentence}>
          {sentence}
        </p>
      )}
      <div class={styles['body']}>{children}</div>
      {isAnswered && (
        <footer class={styles['foot']}>
          {note !== undefined && (
            <span class={styles['note']} title={note}>
              {note}
            </span>
          )}
          {cancel !== undefined && <Button label={cancel} onActivate={onClose} />}
          {foot}
        </footer>
      )}
    </section>
  );
};

export { Window };
