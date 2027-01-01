// InviteWindow: the friends who can be asked into the room, narrowed by the search above them.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { InviteWindowProperties } from '#generated/widgets/dialogs/invite-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { FriendRow } from './friend-row.tsx';
import type { Friend } from './friend-row.tsx';
import styles from './invite-window.module.css';

type Around = Omit<InviteWindowProperties, 'onInvite'> & {
  /** The friends that fit the search, in their order. */
  readonly friends: readonly Friend[];
  /** Called with the search as written, so whoever placed the window narrows the list at once. */
  readonly onChange?: ((text: string) => void) | undefined;
  /** Called with the name of the friend, so whoever placed the window asks them into the room. */
  readonly onInvite: (name: string) => void;
};

const InviteWindow = ({ friends, onChange, onClose, onCopy, onInvite, value }: Around): JSX.Element => {
  const foot = useMemo(
    () => <Button label={texts['people/copy-address']} onActivate={onCopy} sign="copy" size="small" />,
    [onCopy],
  );
  return (
    <Window className={styles['frame']} foot={foot} onClose={onClose} title={texts['actions/invite']}>
      <span class={styles['search']}>
        <Field
          hint={texts['people/invite-search']}
          label={texts['people/invite-search']}
          onChange={onChange}
          value={value}
        />
      </span>
      <div class={styles['list']}>
        {friends.map((friend) => (
          <FriendRow friend={friend} key={friend.name} onInvite={onInvite} />
        ))}
        {friends.length === 0 && <p class={styles['none']}>{texts['people/invite-none']}</p>}
      </div>
    </Window>
  );
};

export { InviteWindow };
export type { Friend } from './friend-row.tsx';
