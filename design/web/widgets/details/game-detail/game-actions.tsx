// GameActions: watching the game and joining it, at the foot of its detail.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './game-detail.module.css';

interface Around {
  /** The room is full: joining stands down, watching stays. */
  readonly full: boolean;
  /** The words of joining the game. */
  readonly join: string;
  /** Called when joining is pressed, so whoever placed the detail joins the game. */
  readonly onJoin: () => void;
  /** Called when watching is pressed, so whoever placed the detail watches the game. */
  readonly onObserve: () => void;
  /** In a small one, watching has no sign, so that the words of joining are read whole. */
  readonly room: 'small' | 'whole';
}

const GameActions = ({ full, join, onJoin, onObserve, room }: Around): JSX.Element => (
  <span class={styles['actions']}>
    <span class={styles['observe']}>
      <Button label={texts['players/observe']} onActivate={onObserve} sign={room === 'small' ? undefined : 'watch'} />
    </span>
    <span class={styles['join']}>
      <Button disabled={full} kind="main" label={join} onActivate={onJoin} />
    </span>
  </span>
);

export { GameActions };
