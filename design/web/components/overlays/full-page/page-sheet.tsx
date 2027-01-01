// PageSheet: what stands on a page over the whole screen. On a very wide one it stays together in the middle.
import type { JSX, VNode } from 'preact';
import type { FullPageProperties } from '#generated/components/overlays/full-page.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { HeadLine } from '#parts/primitives/surfaces/head-line/head-line.tsx';
import styles from './full-page.module.css';

interface Sheet extends Pick<FullPageProperties, 'note' | 'onClose' | 'title'> {
  /** The content. What is longer than its place scrolls inside itself. */
  readonly children?: VNode | readonly VNode[] | undefined;
  /** What answers the page, at its lower edge. */
  readonly foot?: VNode | undefined;
  readonly low: boolean;
  /** What narrows or changes the content, in the row under the head. */
  readonly tools?: VNode | undefined;
}

const PageSheet = ({ children, foot, low, note, onClose, title, tools }: Sheet): JSX.Element => (
  <div class={styles['sheet']} data-low={low || undefined}>
    <header class={styles['head']}>
      <Button kind="quiet" label={texts['actions/back']} onActivate={onClose} sign="back" words="spoken" />
      <h1 class={styles['title']} title={title}>
        {title}
      </h1>
      {note !== undefined && !low && (
        <span class={styles['note']} title={note}>
          {note}
        </span>
      )}
      {!low && <HeadLine />}
    </header>
    {tools !== undefined && <div class={styles['tools']}>{tools}</div>}
    <div class={styles['body']}>{children}</div>
    {foot !== undefined && <footer class={styles['foot']}>{foot}</footer>}
  </div>
);

export { PageSheet };
export type { Sheet };
