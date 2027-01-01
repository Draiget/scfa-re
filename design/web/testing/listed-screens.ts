// The screens on which a whole page is measured: each of the preview's list, and windows that are not as large as their
// Screen.
import { screens } from '#generated/screens.ts';

interface Screen {
  readonly high: number;
  readonly input: 'pointer' | 'touch';
  readonly name: string;
  readonly wide: number;
}

const TOUCHED = new Set(['Tablet', 'Phone']);

const LISTED: readonly Screen[] = screens.map(({ across, device, down, name }) => ({
  high: Math.floor(down),
  input: TOUCHED.has(device) ? 'touch' : 'pointer',
  name: `${device} ${name}`,
  wide: Math.floor(across),
}));

/** What a computer shows: a page that must stand on each of them. */
const COMPUTERS = LISTED.filter(({ name }) => name.startsWith('PC '));

const WINDOWS: readonly Screen[] = [
  { high: 900, input: 'pointer', name: 'window 1512', wide: 1512 },
  { high: 805, input: 'pointer', name: 'window 1512 under its bars', wide: 1512 },
  { high: 1080, input: 'pointer', name: 'window 1920', wide: 1920 },
  { high: 800, input: 'pointer', name: 'window 1280', wide: 1280 },
  { high: 360, input: 'touch', name: 'long small phone', wide: 740 },
  { high: 844, input: 'pointer', name: 'narrow window', wide: 390 },
  { high: 740, input: 'pointer', name: 'narrowest window', wide: 360 },
  { high: 600, input: 'pointer', name: 'little window', wide: 500 },
  { high: 1000, input: 'pointer', name: 'high window', wide: 700 },
  { high: 625, input: 'pointer', name: 'window above the flat ones', wide: 1000 },
  { high: 750, input: 'touch', name: 'folded open', wide: 832 },
  { high: 753, input: 'touch', name: 'little tablet', wide: 1204 },
  { high: 1440, input: 'pointer', name: 'window 2560', wide: 2560 },
  { high: 1440, input: 'pointer', name: 'window 3440', wide: 3440 },
  { high: 2160, input: 'pointer', name: 'window 3840', wide: 3840 },
  { high: 1180, input: 'touch', name: 'upright tablet', wide: 820 },
  { high: 630, input: 'pointer', name: 'low window', wide: 900 },
  { high: 700, input: 'pointer', name: 'window 1000', wide: 1000 },
  { high: 960, input: 'pointer', name: 'window 1400', wide: 1400 },
  { high: 900, input: 'pointer', name: 'window 1920 by 960 in its units', wide: 1800 },
  { high: 720, input: 'pointer', name: 'television 3840 by 2020 in its units', wide: 1369 },
];

/** Each size once, by its name: two screens of one size are one for a page. */
const SCREEN_OF: ReadonlyMap<string, Screen> = new Map(
  [...WINDOWS, ...LISTED].map((screen) => [`${screen.wide}x${screen.high}, ${screen.input}`, screen]),
);
const SCREENS: readonly Screen[] = [...SCREEN_OF.values()];

export { COMPUTERS, SCREENS, SCREEN_OF };
export type { Screen };
