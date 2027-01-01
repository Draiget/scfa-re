// RoomFoot: why the game cannot start yet, Ready and Launch. Whoever places it says why, and gives it.
// The reminder while the own faction is not chosen yet.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/widgets/bars/room-foot.ts';
import type { RoomFootProperties } from '#generated/widgets/bars/room-foot.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { ReadyButton } from '#parts/components/actions/ready-button/ready-button.tsx';
import styles from './room-foot.module.css';

interface Around extends RoomFootProperties {
  /** What reminds the player that his faction is not chosen yet. Without it the kept place stays empty. */
  readonly reminder?: VNode;
}

const RoomFoot = ({
  mode = first.mode,
  observing = first.observing,
  onLaunch,
  onReady,
  ready = first.ready,
  reminder,
  role = first.role,
  room = first.room,
  undecided = first.undecided,
  why,
}: Around): JSX.Element => {
  const isGuest = role === 'guest';
  const isNarrow = room === 'narrow';
  return (
    <footer class={styles['frame']} data-mode={mode} data-role={role} data-room={room}>
      <span class={styles['reminder']}>{undecided ? reminder : undefined}</span>
      <output class={styles['why']} title={why}>
        <span class={styles['words']}>{why}</span>
      </output>
      <span class={styles['ready']}>
        {mode === 'multiplayer' && (
          <ReadyButton
            disabled={observing}
            label={texts['players/ready']}
            onToggle={onReady}
            ready={ready}
            size={isGuest ? 'wide' : 'normal'}
          />
        )}
      </span>
      <span class={styles['launch']}>
        {!isGuest && (
          <Button
            disabled={why !== undefined}
            kind="main"
            label={isNarrow ? texts['actions/launch'] : texts['actions/launch-game']}
            note={isNarrow ? why : undefined}
            onActivate={onLaunch}
            size={isNarrow ? 'normal' : 'wide'}
          />
        )}
      </span>
    </footer>
  );
};

export { RoomFoot };
