// DetailTitle: the picture of what is pointed at beside its name, with a line on what it is.
import type { JSX, VNode } from 'preact';
import styles from './ban-detail.module.css';

interface Given {
  /** The picture. */
  readonly children: VNode;
  readonly name: string;
  readonly note: string;
}

const DetailTitle = ({ children, name, note }: Given): JSX.Element => (
  <header class={styles['title']}>
    {children}
    <span class={styles['words']}>
      <h2 class={styles['name']}>{name}</h2>
      <span class={styles['more']}>{note}</span>
    </span>
  </header>
);

export { DetailTitle };
