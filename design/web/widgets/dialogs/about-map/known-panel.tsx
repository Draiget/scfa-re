// KnownPanel: the plate beside the picture, on which all that is known of the map stands.
import { h } from 'preact';
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { Detail } from './detail.tsx';
import type { Known } from './detail.tsx';
import styles from './about-map.module.css';

const KnownPanel = (given: Known): JSX.Element => {
  const detail: JSX.Element = h(Detail, given);
  return (
    <div class={styles['known']}>
      <Panel label={texts['maps/about']}>{detail}</Panel>
    </div>
  );
};

export { KnownPanel };
