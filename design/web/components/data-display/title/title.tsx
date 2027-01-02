// Title: the first line of a panel. What stands before and after its words comes from whoever places it.
import type { JSX, VNode } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { first } from '#generated/components/data-display/title.ts';
import type { TitleProperties } from '#generated/components/data-display/title.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './title.module.css';

interface Around extends Omit<TitleProperties, 'onClose'> {
  readonly badge?: VNode;
  readonly beside?: VNode | undefined;
  /** What the cross does. A title that stays open gives none. */
  readonly onClose?: (() => void) | undefined;
}

const Title = ({
  badge,
  beside,
  closable = first.closable,
  lamp = first.lamp,
  note,
  onClose,
  text,
}: Around): JSX.Element => (
  <header class={styles['frame']} data-lamp={lamp || undefined}>
    {badge}
    <h2 class={styles['text']}>{text}</h2>
    <span class={styles['note']}>{note}</span>
    {beside}
    {closable && onClose !== undefined && (
      <Button
        kind="quiet"
        label={texts['actions/close']}
        onActivate={onClose}
        sign="remove"
        size="small"
        words="spoken"
      />
    )}
  </header>
);

export { Title };
