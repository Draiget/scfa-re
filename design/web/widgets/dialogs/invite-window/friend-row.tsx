// One friend in the invite window: a stand-in for the picture, where they are, and asking them or the mark that they are away.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Tag } from '#parts/components/status/tag/tag.tsx';
import { Avatar } from '#parts/primitives/graphics/avatar/avatar.tsx';
import styles from './invite-window.module.css';

/** One friend of the player, and whether asking is possible and already done. */
interface Friend {
  /** The friend was already asked into this room. Without it: not asked. */
  readonly asked?: boolean;
  /** The friend is here and can be asked. Without it the friend is offline. */
  readonly here?: boolean;
  readonly name: string;
  /** Where the friend is now, in words from whoever placed the window. */
  readonly where: string;
}

interface Given {
  readonly friend: Friend;
  /** Called with the name of the friend, so whoever placed the window asks them into the room. */
  readonly onInvite: (name: string) => void;
}

const FriendRow = ({ friend, onInvite }: Given): JSX.Element => {
  const { asked = false, here = false, name, where } = friend;
  const invite = useCallback((): void => {
    onInvite(name);
  }, [name, onInvite]);
  return (
    <div class={styles['entry']}>
      <Avatar name={name} />
      <span class={styles['words']}>
        <span class={styles['name']} title={name}>
          {name}
        </span>
        <span class={styles['where']} title={where}>
          {where}
        </span>
      </span>
      {here ? (
        <Button
          label={asked ? texts['people/invited'] : texts['actions/invite']}
          lit={asked}
          onActivate={invite}
          sign={asked ? 'done' : undefined}
          size="small"
        />
      ) : (
        <Tag label={texts['people/offline']} />
      )}
    </div>
  );
};

export { FriendRow };
export type { Friend };
