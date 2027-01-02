// AboutRoom: the title, rules and who may join of this room. The host writes them, a guest reads them.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/about-room.ts';
import type { AboutRoomProperties } from '#generated/widgets/dialogs/about-room.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { Body } from './body.tsx';

interface Around extends AboutRoomProperties {
  /** Called with the new words on each keystroke. */
  readonly onPassword?: ((text: string) => void) | undefined;
  readonly onRange?: ((text: string) => void) | undefined;
  readonly onRules?: ((text: string) => void) | undefined;
  readonly onTitle?: ((text: string) => void) | undefined;
}

const AboutRoom = (given: Around): JSX.Element => {
  const {
    friends = first.friends,
    guest = first.guest,
    host,
    onClose,
    onFriends,
    onPassword,
    onRange,
    onRules,
    onSave,
    onTitle,
    password,
    range,
    rated = first.rated,
    rules,
    title,
  } = given;
  const isUnnamed = title.trim() === '';
  const foot = useMemo(
    () =>
      guest ? undefined : <Button disabled={isUnnamed} kind="main" label={texts['actions/save']} onActivate={onSave} />,
    [guest, isUnnamed, onSave],
  );
  return (
    <Window
      cancel={texts['menu-games/cancel']}
      foot={foot}
      kind="window"
      onClose={onClose}
      title={guest ? title : texts['room/this-room']}
    >
      <Body
        friends={friends}
        guest={guest}
        host={host}
        onFriends={onFriends}
        onPassword={onPassword}
        onRange={onRange}
        onRules={onRules}
        onTitle={onTitle}
        password={password}
        range={range}
        rated={rated}
        rules={rules}
        title={title}
      />
    </Window>
  );
};

export { AboutRoom };
