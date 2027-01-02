// Icon: a drawing of a thing or an action, in the colour of the words around it. icon.module.css says how large.
import type { JSX } from 'preact';
import { first } from '#generated/primitives/graphics/icon.ts';
import type { IconProperties } from '#generated/primitives/graphics/icon.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import styles from './icon.module.css';

const Icon = ({ sign, size = first.size }: IconProperties): JSX.Element => (
  <span class={styles['frame']} data-size={size}>
    <Drawing class={styles['drawing']} drawn={icons.action[sign]} />
  </span>
);

export { Icon };
