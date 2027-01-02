// TallyPart: the lines that belong together, under their name.
import type { JSX, VNode } from 'preact';
import styles from './ban-tally.module.css';

interface Given {
  readonly children: VNode | readonly VNode[];
  readonly name: string;
}

const TallyPart = ({ children, name }: Given): JSX.Element => (
  <section class={styles['part']}>
    <h4 class={styles['cap']}>{name}</h4>
    {children}
  </section>
);

export { TallyPart };
