// What the corners of the menu hold: who is signed in, the server, the notices, and which of their windows is open.
import { useEffect, useMemo, useState } from 'preact/hooks';
import { nameOfAll, partsOf } from '#catalogue/opened.ts';
import type { Opening } from '#catalogue/opened.ts';
import { ACCOUNTS, NOTICES, SERVERS } from './words-of-corners.ts';

const CORNERS = ['account', 'accounts', 'look', 'more', 'notices', 'quit', 'server'] as const;

type Corner = (typeof CORNERS)[number];

interface Held {
  readonly isLinking: boolean;
  readonly isRead: boolean;
  readonly isSignedIn: boolean;
  readonly name: string;
  readonly server: string;
}

interface Corners extends Held {
  readonly link: 'connected' | 'connecting' | 'signed-out';
  readonly onAccount: () => void;
  readonly onAccounts: () => void;
  readonly onClose: () => void;
  readonly onLook: () => void;
  readonly onMore: () => void;
  readonly onNotices: () => void;
  readonly onQuit: () => void;
  readonly onServer: () => void;
  /** Makes the link to the server anew. */
  readonly relink: () => void;
  readonly sign: () => void;
  /** Without it, none of the windows is open. */
  readonly shows: Corner | undefined;
  readonly switchTo: (name: string) => void;
  readonly unread: number;
  readonly changeServer: (server: string) => void;
}

const START: Held = {
  isLinking: false,
  isRead: false,
  isSignedIn: true,
  name: ACCOUNTS[0],
  server: SERVERS[0],
};

/** How long the link to a server takes, in milliseconds. */
const LINK_TIME = 1400;

/** `page`: the page of the menu under the window; without it the first one. */
const useCorners = ({ onOpened, opened }: Opening, page: string | undefined): Corners => {
  const shows = CORNERS.find((corner) => corner === partsOf(opened).at(-1));
  const [held, setHeld] = useState(START);
  const { isLinking, isRead, isSignedIn } = held;
  const heard = useMemo(() => {
    const change = (part: Partial<Held>): void => {
      setHeld((before) => ({ ...before, ...part }));
    };
    const onClose = (): void => {
      onOpened(nameOfAll([page]));
    };
    const show = (shown: Corner) => (): void => {
      onOpened(nameOfAll([page, shown]));
    };
    return {
      changeServer: (server: string): void => {
        change({ isLinking: true, server });
        onClose();
      },
      onAccount: show('account'),
      onAccounts: show('accounts'),
      onClose,
      onLook: show('look'),
      onMore: show('more'),
      onNotices: show('notices'),
      onQuit: show('quit'),
      onServer: show('server'),
      relink: (): void => {
        change({ isLinking: true });
        close();
      },
      sign: (): void => {
        setHeld((before) => ({
          ...before,
          isLinking: !before.isSignedIn,
          isSignedIn: !before.isSignedIn,
        }));
        close();
      },
      switchTo: (name: string): void => {
        change({ isLinking: true, isSignedIn: true, name });
        close();
      },
    };
  }, [onOpened, page]);
  useEffect(() => {
    if (shows === 'notices') {
      setHeld((before) => ({ ...before, isRead: true }));
    }
  }, [shows]);
  useEffect(() => {
    const timer = isLinking
      ? setTimeout(() => {
          setHeld((before) => ({ ...before, isLinking: false }));
        }, LINK_TIME)
      : undefined;
    return (): void => {
      clearTimeout(timer);
    };
  }, [isLinking, held.server]);
  const linked = isLinking ? 'connecting' : 'connected';
  return {
    ...held,
    ...heard,
    link: isSignedIn ? linked : 'signed-out',
    shows,
    unread: isRead ? 0 : NOTICES.length,
  };
};

export { useCorners };
export type { Corners };
