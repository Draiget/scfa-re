// Line: choices of one kind in the panel of a place. What they are is said to a screen reader; it is written before them
// Only where they are bare numbers.
import type { JSX, VNode } from 'preact';
import styles from './seat-panel.module.css';

interface LineProperties {
  readonly children: readonly VNode[];
  readonly kind: 'colours' | 'factions' | 'places' | 'teams';
  readonly label: string;
}

const Line = ({ children, kind, label }: LineProperties): JSX.Element => {
  const cells = (
    <fieldset aria-label={label} class={styles[kind]}>
      {children}
    </fieldset>
  );
  return kind === 'places' || kind === 'teams' ? (
    <div class={styles['line']}>
      <span aria-hidden="true" class={styles['caption']}>
        {label}
      </span>
      {cells}
    </div>
  ) : (
    cells
  );
};

export { Line };
