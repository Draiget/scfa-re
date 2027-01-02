// Line: choices of one kind in the panel of a place. What they are is said to a screen reader; it is written before them
// Only where they are bare numbers.
import type { JSX, VNode } from 'preact';
import styles from './seat-panel.module.css';

interface LineProperties {
  readonly children: readonly VNode[];
  readonly kind: 'colours' | 'factions' | 'people' | 'places' | 'teams';
  readonly label: string;
  /** What is used most of the whole panel: it stands at the pointer, and has the keys first. */
  readonly nearest?: boolean;
}

/** What is written before its choices too. */
const CAPTIONED: ReadonlySet<LineProperties['kind']> = new Set(['people', 'places', 'teams']);

const Line = ({ children, kind, label, nearest = false }: LineProperties): JSX.Element => {
  const cells = (
    <fieldset aria-label={label} class={styles[kind]} data-nearest={nearest || undefined}>
      {children}
    </fieldset>
  );
  return CAPTIONED.has(kind) ? (
    <div class={styles[kind === 'people' ? 'names' : 'line']}>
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
