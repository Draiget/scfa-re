// FilesEntry: one missing thing, its kind beside its whole words, in one row of the list.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import type { ToGet } from './to-get.ts';
import styles from './files-window.module.css';

interface Around {
  /** What this missing thing is: the map or a mod that the game gets, with its size where it has one. */
  readonly item: ToGet;
}

/** The whole words of one missing thing, with its size where it has one. */
const wholeOf = ({ name, size }: ToGet): string => (size === undefined ? name : `${name}, ${size}`);

const FilesEntry = ({ item }: Around): JSX.Element => (
  <div class={styles['entry']}>
    <dt class={styles['kind']}>{item.kind === 'map' ? texts['menu-games/map'] : texts['menu-games/mod']}</dt>
    <dd class={styles['name']} title={wholeOf(item)}>
      {wholeOf(item)}
    </dd>
  </div>
);

export { FilesEntry };
