// FactionSign: whose army a player leads. The theme of the faction that it names gives it its colour.
import type { JSX } from 'preact';
import { first } from '#generated/primitives/graphics/faction-sign.ts';
import type { FactionSignProperties } from '#generated/primitives/graphics/faction-sign.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import styles from './faction-sign.module.css';

/** In the order of the drawing: above, at the right, at the left and below. */
const PIECES = ['uef', 'seraphim', 'aeon', 'cybran'] as const;
const { areas, box } = icons.motif.lot;

const FactionSign = ({ faction, kind = first.kind, label }: FactionSignProperties): JSX.Element => (
  <span
    aria-label={label}
    class={styles['frame']}
    data-faction={faction}
    data-kind={kind}
    role={label === undefined ? 'presentation' : 'img'}
  >
    {faction === undefined ? (
      <svg aria-hidden="true" class={styles['sign']} viewBox={`0 0 ${String(box)} ${String(box)}`}>
        {PIECES.map((one, index) => (
          <path class={styles['piece']} d={areas[index]} data-faction={one} key={one} />
        ))}
      </svg>
    ) : (
      <Drawing class={styles['sign']} drawn={icons.faction[faction]} />
    )}
  </span>
);

export { FactionSign };
