// Who plays at this computer, and what can be done about the account.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import type { Corners } from './use-corners.ts';
import { RATING, TITLES } from './words-of-corners.ts';

interface Around {
  readonly corners: Corners;
  /** Opens a page of the menu. */
  readonly onPage: (page: string) => void;
}

const AccountWindow = ({ corners, onPage }: Around): JSX.Element => {
  const { isSignedIn, name, onAccounts, onClose, onLook, onServer, relink, server, sign } = corners;
  const choices = useMemo(
    () => [
      { label: 'Player profile', value: 'profile' },
      { label: TITLES.accounts, value: 'accounts' },
      { label: texts['menu/look-of-menu'], value: 'look' },
      { label: `${TITLES.server}: ${server}`, value: 'server' },
      ...(isSignedIn ? [{ label: 'Link with the server again', value: 'relink' }] : []),
      { label: isSignedIn ? 'Sign out' : 'Sign in with FAF', value: 'sign' },
    ],
    [isSignedIn, server],
  );
  const choose = useMemo(() => {
    const does: Readonly<Record<string, () => void>> = {
      accounts: onAccounts,
      look: onLook,
      profile: (): void => {
        onClose();
        onPage('profile');
      },
      relink,
      server: onServer,
      sign,
    };
    return (value: string): void => {
      does[value]?.();
    };
  }, [onAccounts, onClose, onLook, onPage, onServer, relink, sign]);
  return (
    <Window
      onClose={onClose}
      sentence={isSignedIn ? filled(texts['menu/rating'], { rating: RATING }) : texts['menu/not-signed-in']}
      title={name}
    >
      <ChoiceList choices={choices} label={texts['menu/account']} onChoose={choose} />
    </Window>
  );
};

export { AccountWindow };
