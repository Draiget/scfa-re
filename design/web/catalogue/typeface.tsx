// The typeface shown in itself: one line in each weight that the source names.
import '#generated/foundations/token-samples.css';
import type { JSX } from 'preact';
import styles from './typeface.module.css';

const typefaceShown = (values: readonly { readonly name: string }[]): JSX.Element => (
  <div class={styles['lines']}>
    {values
      .filter(({ name }) => name.startsWith('weight-'))
      .map(({ name }) => (
        <p data-token={name} key={name}>
          {`The words of the game, in ${name}`}
        </p>
      ))}
  </div>
);

export { typefaceShown };
