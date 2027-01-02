// Toast: a short notice above the page. Where the notice took something away, its button gives it back.
import type { JSX } from 'preact';
import { first } from '#generated/components/feedback/toast.ts';
import type { ToastProperties } from '#generated/components/feedback/toast.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './toast.module.css';

const Toast = ({ onUndo, text, undo = first.undo }: ToastProperties): JSX.Element => (
  <output class={styles['frame']} data-undo={undo ? 'true' : undefined}>
    <span>{text}</span>
    {undo && <Button label={texts['actions/undo']} onActivate={onUndo} size="small" />}
  </output>
);

export { Toast };
