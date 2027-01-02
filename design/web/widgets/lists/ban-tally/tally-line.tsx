// TallyLine: the choices of a row beside its name.
import type { JSX, VNode } from 'preact';
import styles from './ban-tally.module.css';

interface Given {
  readonly children: VNode | readonly VNode[];
  readonly name: string;
}

const TallyLine = ({ children, name }: Given): JSX.Element => (
  <div class={styles['line']}>
    <b class={styles['name']}>{name}</b>
    <div class={styles['choices']}>{children}</div>
  </div>
);

export { TallyLine };
