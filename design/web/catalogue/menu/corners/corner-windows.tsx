// What the bar and the foot of the menu open over it: the account, the notices, the way out, the server and the look.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { OverScreen } from '#catalogue/over/over-screen.tsx';
import { AccountWindow } from './account-window.tsx';
import { AccountsWindow } from './accounts-window.tsx';
import { LookOfMenu } from './look-of-menu.tsx';
import { MoreWindow } from './more-window.tsx';
import { NoticesWindow } from './notices-window.tsx';
import { ServerWindow } from './server-window.tsx';
import type { Corners } from './use-corners.ts';
import { WayOut } from './way-out.tsx';

interface Around {
  readonly corners: Corners;
  readonly faction: ComponentProps<typeof LookOfMenu>['faction'];
  readonly form: 'flat' | 'narrow' | 'wide';
  /** A room stands open behind the menu. */
  readonly inRoom: boolean;
  /** Opens a page of the menu. */
  readonly onPage: (page: string) => void;
}

const WINDOWS = {
  account: AccountWindow,
  accounts: AccountsWindow,
  look: LookOfMenu,
  more: MoreWindow,
  notices: NoticesWindow,
  quit: WayOut,
  server: ServerWindow,
} as const;

/** The way out is asked in the middle; the rest opens as a panel, at what was pressed where the screen has room for it there. */
const FROM = { flat: 'sheet', narrow: 'across', wide: 'pressed' } as const;

const windowOf = (shows: keyof typeof WINDOWS, given: Around): JSX.Element => h(WINDOWS[shows], given);

const CornerWindows = (given: Around): JSX.Element | undefined => {
  const { corners, form } = given;
  const { onClose, shows } = corners;
  return (
    shows && (
      <OverScreen from={shows === 'quit' ? 'middle' : FROM[form]} onClose={onClose}>
        {windowOf(shows, given)}
      </OverScreen>
    )
  );
};

export { CornerWindows };
