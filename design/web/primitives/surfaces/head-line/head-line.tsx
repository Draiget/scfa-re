// HeadLine: the light under the head of a page. Whoever places it gives the head a place that it can be measured from.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import { Tiles } from '#parts/foundations/icons/drawing/tiles.tsx';
import styles from './head-line.module.css';

const HeadLine = (): JSX.Element => (
  <span aria-hidden="true" class={styles['frame']}>
    <span class={styles['line']} />
    <Tiles class={styles['stripes']} drawn={icons.motif.slashes} />
  </span>
);

export { HeadLine };
