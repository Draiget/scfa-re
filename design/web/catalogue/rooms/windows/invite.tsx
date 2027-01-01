// The invite panel over the demo room: typing narrows the friends, and asking changes their buttons.
import type { JSX } from 'preact';
import { useCallback, useMemo, useState } from 'preact/hooks';
import { nothing } from '#catalogue/sample.ts';
import { InviteWindow } from '#parts/widgets/dialogs/invite-window/invite-window.tsx';
import type { Friend } from '#parts/widgets/dialogs/invite-window/invite-window.tsx';

const FRIENDS: readonly Friend[] = [
  { here: true, name: 'Saltwind', where: 'On Steam' },
  { here: true, name: 'oldtimer_44', where: 'Plays Open Palms' },
  { here: false, name: 'M3RT1N99', where: 'Offline' },
];

interface InviteDemoProps {
  readonly onClose: () => void;
  /** Told the name of the friend who was asked, so the room can ask them. */
  readonly onInvite?: ((name: string) => void) | undefined;
}

const InviteDemo = ({ onClose, onInvite }: InviteDemoProps): JSX.Element => {
  const [search, setSearch] = useState('');
  const [asked, setAsked] = useState<readonly string[]>([]);
  const onChange = useCallback((text: string): void => {
    setSearch(text);
  }, []);
  const ask = useCallback(
    (name: string): void => {
      setAsked((before) => (before.includes(name) ? before : [...before, name]));
      onInvite?.(name);
    },
    [onInvite],
  );
  const friends = useMemo(() => {
    const wanted = search.trim().toLowerCase();
    return FRIENDS.filter((friend) => friend.name.toLowerCase().includes(wanted)).map((friend) => ({
      ...friend,
      asked: asked.includes(friend.name),
    }));
  }, [asked, search]);
  return (
    <InviteWindow
      friends={friends}
      onChange={onChange}
      onClose={onClose}
      onCopy={nothing}
      onInvite={ask}
      value={search}
    />
  );
};

export { InviteDemo };
