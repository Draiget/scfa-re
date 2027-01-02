// TitleWords: the title of the room and who is its host: the host stands under the title.
import type { JSX } from 'preact';
import styles from './room-head.module.css';

interface Around {
  readonly tail: string;
  readonly title: string;
}

const TitleWords = ({ tail, title }: Around): JSX.Element => (
  <span class={styles['words']}>
    <span class={styles['name']}>{title}</span>
    <span class={styles['host']}>{tail}</span>
  </span>
);

export { TitleWords };
