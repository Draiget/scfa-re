// The words and answers of the windows that the corners of the menu open.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Notice } from '#parts/widgets/lists/bell-list/bell-list.tsx';

const RATING = 1240;

/** The accounts that are known on this computer. The first one plays. */
const ACCOUNTS = ['SergiusDu', 'WinoGarcia'] as const;

/** The servers of FAF. The first one is in use. */
const SERVERS = [texts['menu/server-name'], 'Test server'] as const;

const TITLES = { accounts: 'Switch account', server: 'FAF server' } as const;

const NOTICES: readonly Notice[] = [
  {
    action: texts['samples/notice-action'],
    name: texts['samples/notice-name'],
    text: texts['samples/notice-text'],
    value: 'invited',
  },
  {
    action: texts['samples/notice-action-2'],
    name: texts['samples/notice-name-2'],
    text: '2026.12, with the next start',
    value: 'version',
  },
  { name: 'WinoGarcia is online', text: 'In the menu', value: 'online' },
];

export { ACCOUNTS, NOTICES, RATING, SERVERS, TITLES };
