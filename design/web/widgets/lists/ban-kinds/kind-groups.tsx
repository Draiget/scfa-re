// KindGroups: every kind that can be banned, flat, in the groups of the game.
import { h } from 'preact';
import type { JSX } from 'preact';
import { KindLine } from './kind-line.tsx';
import type { Kinds } from './kind-line.tsx';
import styles from './ban-kinds.module.css';

const KindGroups = (given: Kinds): JSX.Element => (
  <>
    {given.catalogue.tree.map(({ rows, title }) => (
      <section class={styles['group']} key={title}>
        <h3 class={styles['cap']}>{title}</h3>
        {rows.map((row) => h(KindLine, { ...given, key: row.name, row }))}
      </section>
    ))}
  </>
);

export { KindGroups };
