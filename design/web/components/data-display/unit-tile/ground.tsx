// The ground that a unit stands on, in the colour of its faction: a plain for land, a bright sky for air, waves for the sea,
// Half and half for both.
import type { JSX } from 'preact';
import type { UnitTileProperties } from '#generated/components/data-display/unit-tile.ts';
import { GroundSky } from './ground-sky.tsx';
import { GroundWaves } from './ground-waves.tsx';
import styles from './unit-tile.module.css';

const Ground = ({ kind }: { readonly kind: UnitTileProperties['ground'] }): JSX.Element => (
  <svg aria-hidden="true" class={styles['ground']} data-ground={kind}>
    {kind === 'air' && <GroundSky />}
    {(kind === 'land' || kind === 'amphibious') && <rect class={styles['plain']} height="32%" width="100%" y="68%" />}
    {(kind === 'sea' || kind === 'amphibious') && <GroundWaves />}
  </svg>
);

export { Ground };
