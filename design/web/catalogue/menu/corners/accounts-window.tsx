// The accounts that are known on this computer, one of which plays.
import type { JSX } from 'preact';
import { OneOf } from './one-of.tsx';
import type { Corners } from './use-corners.ts';
import { ACCOUNTS, TITLES } from './words-of-corners.ts';

interface Around {
  readonly corners: Corners;
}

const AccountsWindow = ({ corners: { name, onClose, switchTo } }: Around): JSX.Element => (
  <OneOf chosen={name} names={ACCOUNTS} onChoose={switchTo} onClose={onClose} title={TITLES.accounts} />
);

export { AccountsWindow };
