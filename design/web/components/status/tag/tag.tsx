// Tag: a small word in a frame, calm or warning.
import type { JSX } from 'preact';
import { first } from '#generated/components/status/tag.ts';
import type { TagProperties } from '#generated/components/status/tag.ts';
import styles from './tag.module.css';

const Tag = ({ label, warn = first.warn }: TagProperties): JSX.Element => (
  <span class={styles['frame']} data-warn={warn ? 'true' : undefined}>
    {label}
  </span>
);

export { Tag };
