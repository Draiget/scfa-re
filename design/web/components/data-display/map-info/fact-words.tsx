// FactWords: the name of the map, and under it its size, its places and its deposits.
import type { JSX } from 'preact';
import { Deposits } from './deposits.tsx';
import styles from './map-info.module.css';

interface Around {
  readonly ground: string;
  readonly hydrocarbon: number | undefined;
  readonly mass: number;
  readonly name: string;
}

const FactWords = ({ ground, hydrocarbon, mass, name }: Around): JSX.Element => (
  <span class={styles['facts']}>
    <span class={styles['name']}>{name}</span>
    <span class={styles['line']}>
      <span class={styles['size']}>{ground}</span>
      <Deposits hydrocarbon={hydrocarbon} mass={mass} />
    </span>
  </span>
);

export { FactWords };
