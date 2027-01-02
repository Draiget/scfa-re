// A page that is described and not drawn yet: its name, and that it is so.
import type { JSX } from 'preact';
import { nameOf } from '#catalogue/menu/ways.ts';
import styles from './pages.module.css';

const UndrawnPage = ({ page }: { readonly page: string }): JSX.Element => (
  <div class={styles['undrawn']}>
    <h1 class={styles['name']}>{nameOf(page)}</h1>
    <p class={styles['note']}>
      {page === 'options' ? 'The settings stay as they are today.' : 'Described, not drawn yet.'}
    </p>
  </div>
);

export { UndrawnPage };
