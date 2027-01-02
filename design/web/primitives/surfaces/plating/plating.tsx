// Plating: the ground of a large plate. It is the first thing on the plate, and everything that stands over it is placed.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import type { PlatingProperties } from '#generated/primitives/surfaces/plating.ts';
import { Drawing } from '#drawing';
import { Tiles } from '#parts/foundations/icons/drawing/tiles.tsx';
import styles from './plating.module.css';

const CORNERS = ['upper-start', 'upper-end', 'lower-start', 'lower-end'] as const;

const Plating = ({ faction }: PlatingProperties): JSX.Element => (
  <span aria-hidden="true" class={styles['frame']}>
    <Tiles class={styles['motif']} drawn={icons.motif[faction ?? 'uef']} />
    {faction !== undefined && <Drawing class={styles['emblem']} drawn={icons.faction[faction]} />}
    <span class={styles['beam']} />
    <Tiles class={styles['hatch']} drawn={icons.motif.slashes} />
    {CORNERS.map((corner) => (
      <span key={corner} class={styles[corner]} />
    ))}
    <span class={styles['gauge']}>
      <Tiles class={styles['scale']} drawn={icons.motif.gauge} />
      <span class={styles['mark']} />
    </span>
  </span>
);

export { Plating };
