// EdgeAndEmblem: what makes a card of the rules this game: the lamp at its edge, and the sign of the faction in its corner.
import type { JSX } from 'preact';
import { icons } from '#generated/foundations/icons.ts';
import type { RuleRowProperties } from '#generated/components/data-display/rule-row.ts';
import { Drawing } from '#drawing';
import { Tiles } from '#parts/foundations/icons/drawing/tiles.tsx';
import styles from './rule-row.module.css';

const EdgeAndEmblem = ({ faction }: Pick<RuleRowProperties, 'faction'>): JSX.Element => (
  <>
    {faction !== undefined && <Drawing class={styles['emblem']} drawn={icons.faction[faction]} />}
    <Tiles class={styles['edge']} drawn={icons.motif.dashes} />
  </>
);

export { EdgeAndEmblem };
