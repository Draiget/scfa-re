// Which form of the room a screen of a size has, and how much room each form leaves.
import type { ComponentProps } from 'preact';
import type { MapInfo } from '#parts/components/data-display/map-info/map-info.tsx';
import type { RoomWays } from '#parts/components/actions/room-ways/room-ways.tsx';
import type { RoomHead } from '#parts/widgets/bars/room-head/room-head.tsx';
import type { PlayerList } from '#parts/widgets/lists/player-list/player-list.tsx';
import type { RoomPage } from '#parts/screens/scenes/room-page/room-page.tsx';
import type { RestrictionsPage } from '#parts/screens/scenes/restrictions-page/restrictions-page.tsx';

type Ground = NonNullable<ComponentProps<typeof MapInfo>['room']>;
type Form = NonNullable<ComponentProps<typeof RoomPage>['form']>;
type List = Extract<ComponentProps<typeof PlayerList>['room'], 'middle' | 'narrow' | 'wide'>;
type Talk = NonNullable<ComponentProps<typeof RoomPage>['talk']>;
type Page = NonNullable<ComponentProps<typeof RestrictionsPage>['form']>;

type Ways = NonNullable<ComponentProps<typeof RoomWays>['room']>;
type Head = NonNullable<ComponentProps<typeof RoomHead>['room']>;

interface Rooms {
  readonly head: Head;
  readonly list: List;
  readonly map: Ground;
  /** How the columns of a page over the room are laid out. */
  readonly page: Page;
  readonly talk: Talk;
  readonly ways: Ways;
}

/** A phone held sideways, or a window as low as one. */
const FLAT = 620;
/** Narrower for its height than this, a screen has no room beside the map for all that is set. */
const SQUARE = 1.45;
const WIDE = 1400;
/** From this on, a page over the room has its columns with pictures. */
const PAGE_WIDE = 1600;
/** All that is set stands beside the map at once only on a screen that is as high as this. */
const SQUARE_LEAST = 690;
/** Lower than this, the lines of the players and all below them stand closer together. */
const WIDE_LEAST = 850;
/** A higher window that is narrower than this has no room beside the map at all. */
const TALL = 800;
/** So is a low one that is narrower than this. */
const TALL_LOW = 640;

/** How wide the map is for its height, with what stands around both it and the blocks beside it. */
const MAP = 0.905;
const AROUND = 48;
/** What the head of the room needs so that its name is whole with the word for it and every button beside it, and without
 * that word. With less, the saved games stand behind More. */
const HEAD_WHOLE = 820;
const HEAD_IN_WORDS = 560;
/** What the line under the map needs so that every way out of the room has its words in it. */
const WAYS_IN_WORDS = 960;
/** What the blocks beside the map need when they stand far apart, and when they stand close. */
const APART = 600;
const CLOSE = 460;
/** What the chat needs so that a message of a common length stands in one line. */
const IN_ONE_LINE = 420;
/** What stands around and between the two halves of a square screen. */
const AROUND_HALVES = 40;

/** How much room each form leaves for the blocks, and how far apart all things stand in it. */
const ROOMS = {
  flat: { foot: 'narrow', list: 'narrow', map: 'narrow', page: 'flat', space: 'narrow', ways: 'narrow' },
  small: { foot: 'middle', list: 'middle', map: 'middle', page: 'small', space: 'compact', ways: 'middle' },
  square: { foot: 'wide', list: 'narrow', map: 'middle', page: 'small', space: 'compact', ways: 'middle' },
  tall: { foot: 'narrow', list: 'narrow', map: 'narrow', page: 'tall', space: 'narrow', ways: 'narrow' },
  wide: { foot: 'wide', list: 'wide', map: 'wide', page: 'wide', space: 'large', ways: 'middle' },
} as const satisfies Readonly<Record<Form, Readonly<Record<string, string>>>>;

const besideMap = (across: number, down: number): number => across - down * MAP - AROUND;

const formOfScreen = (across: number, down: number): Form => {
  if (across < (down > FLAT ? TALL : TALL_LOW)) {
    return 'tall';
  }
  if (down <= FLAT) {
    return 'flat';
  }
  const beside = besideMap(across, down);
  if (across / down < SQUARE || beside < CLOSE) {
    return down < SQUARE_LEAST ? 'flat' : 'square';
  }
  return across < WIDE || beside < APART || down < WIDE_LEAST ? 'small' : 'wide';
};

/** How wide the blocks beside the map are. */
const widthOfBlocks = (across: number, down: number): number =>
  formOfScreen(across, down) === 'square' ? (across - AROUND_HALVES) / 2 : besideMap(across, down);

/** The narrower the chat, the more lines the same talk takes. */
const talkIn = (width: number): Talk => (width < IN_ONE_LINE ? 'high' : 'low');

/** The name of the room keeps its room before the words of the buttons beside it. */
const headIn = (width: number): Head => {
  if (width >= HEAD_WHOLE) {
    return 'wide';
  }
  if (width >= HEAD_IN_WORDS) {
    return 'middle';
  }
  return 'narrow';
};

/** What the line of the map needs so that Change map has its sign too, and on a phone so that Spawn has its words beside the whole name. */
const CHANGE_IN_WORDS = 440;
const SPAWN_IN_WORDS = 364;

/** How wide the map is, which has its line under it. */
const groundIn = (form: Form, across: number, down: number): Ground => {
  if (form === 'square') {
    return widthOfBlocks(across, down) < CHANGE_IN_WORDS ? 'narrow' : 'middle';
  }
  const line = { flat: down * MAP - AROUND, small: undefined, tall: across - AROUND / 2, wide: undefined }[form];
  return line !== undefined && line < SPAWN_IN_WORDS ? 'bare' : ROOMS[form].map;
};

const pageIn = (form: Form, across: number, down: number): Page => {
  if (form === 'tall' || down <= FLAT) {
    return form === 'tall' ? form : 'flat';
  }
  if (across < WIDE) {
    return 'small';
  }
  return across < PAGE_WIDE ? 'middle' : 'wide';
};

/** How much room the blocks have on a screen, where its form alone does not say it. */
const roomsOfScreen = (across: number, down: number): Rooms => {
  const form = formOfScreen(across, down);
  const width = widthOfBlocks(across, down);
  const { list } = ROOMS[form];
  return {
    head: headIn(width),
    list: form === 'square' && width >= CLOSE ? 'middle' : list,
    map: groundIn(form, across, down),
    page: pageIn(form, across, down),
    talk: talkIn(width),
    ways: form === 'wide' && down * MAP >= WAYS_IN_WORDS ? 'wide' : ROOMS[form].ways,
  };
};

export { ROOMS, formOfScreen, roomsOfScreen };
export type { Form, Rooms };
