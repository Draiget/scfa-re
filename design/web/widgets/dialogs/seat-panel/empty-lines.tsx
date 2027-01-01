// OpenSection: what can be done with an open place. It is taken, filled or shut. A guest takes it, and nothing else
// Stands here for him.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './seat-panel.module.css';

interface OpenProperties {
  readonly onCloseMex: () => void;
  readonly onClosePlace: () => void;
  readonly onMoreAi: () => void;
  readonly onTake: () => void;
  readonly still: boolean;
}

const OpenSection = ({ onCloseMex, onClosePlace, onMoreAi, onTake, still }: OpenProperties): JSX.Element => (
  <div class={styles['actions']}>
    <Button label={texts['places/take']} lit onActivate={onTake} size="small" />
    {!still && <Button label={texts['actions/add-ai']} onActivate={onMoreAi} size="small" />}
    {!still && <Button label={texts['places/close']} onActivate={onClosePlace} size="small" />}
    {!still && <Button label={texts['places/close-mex']} onActivate={onCloseMex} size="small" />}
  </div>
);

export { OpenSection };
