// Deposits: how much mass a map has, and how much hydrocarbon where it has any.
import type { JSX } from 'preact';
import type { MapInfoProperties } from '#generated/components/data-display/map-info.ts';
import { Count } from '#parts/components/status/count/count.tsx';
import styles from './map-info.module.css';

const Deposits = ({ hydrocarbon, mass }: Pick<MapInfoProperties, 'hydrocarbon' | 'mass'>): JSX.Element => (
  <span class={styles['deposits']}>
    <Count count={mass} kind="mass" />
    {hydrocarbon !== undefined && <Count count={hydrocarbon} kind="hydrocarbon" />}
  </span>
);

export { Deposits };
