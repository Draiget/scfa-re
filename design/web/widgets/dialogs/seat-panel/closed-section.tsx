// ClosedSection: a closed place has one thing to do, which is to open it again.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './seat-panel.module.css';

interface Around {
  readonly onOpen: () => void;
}

const ClosedSection = ({ onOpen }: Around): JSX.Element => (
  <div class={styles['actions']}>
    <Button label={texts['places/open-again']} lit onActivate={onOpen} size="small" />
  </div>
);

export { ClosedSection };
