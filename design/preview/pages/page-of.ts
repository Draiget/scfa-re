// What an address means in a design: one of its screens, parts or files of the foundations, a level or a group of a level, the
// Start, or no single thing that there is.
import type { Option } from '#preview/address/address.ts';
import type { Design, FoundationMember, Level, PartGroup, ShownPart, ShownScreen } from '#preview/design.ts';
import { FOUNDATIONS, SCREENS } from '#preview/list/entries.ts';
import { ABOUT_OPTION } from './screen/about-option.ts';
import { OPENED, openedOption } from './screen/opened-option.ts';
import { FILTER_OPTIONS } from './screens/filter.ts';
import { REAL_SIZE_OPTIONS } from '#preview/screen/real-size/viewer/real-size-options.ts';
import { screenOption } from '#preview/screen/screen-option.ts';

type PageOfDesign =
  | { readonly kind: 'foundation'; readonly file: FoundationMember }
  | { readonly kind: 'group'; readonly group: PartGroup }
  | { readonly kind: 'level'; readonly level: Level }
  | { readonly kind: 'part'; readonly part: ShownPart }
  | { readonly kind: 'screen'; readonly screen: ShownScreen }
  | { readonly kind: 'start' }
  | { readonly kind: 'unknown' };

const UNKNOWN = { kind: 'unknown' } as const;

const withId = <Thing extends { readonly id: string }>(things: readonly Thing[], id: string): Thing | undefined =>
  things.find((one) => one.id === id);

/** A file of the foundations lies in its group: `foundations/icons/action`. */
const fileIn = ({ foundations }: Design, path: string): FoundationMember | undefined => {
  const [folder, group = '', file = '', ...more] = path.split('/');
  return folder === FOUNDATIONS && more.length === 0
    ? withId(withId(foundations, group)?.members ?? [], file)
    : undefined;
};

/** What lies in a level has the address of the level before its own name. */
const inLevel = ({ levels, parts, screens }: Design, path: string): PageOfDesign => {
  const [folder = '', id = '', ...more] = path.split('/');
  const level = withId(levels, folder);
  if (level === undefined || more.length > 0) {
    return UNKNOWN;
  }
  const part = parts.find((one) => one.level === folder && one.id === id);
  const screen = folder === SCREENS ? withId(screens, id) : undefined;
  const group = withId(level.groups, id);
  if (part !== undefined) {
    return { kind: 'part', part };
  }
  if (screen !== undefined) {
    return { kind: 'screen', screen };
  }
  if (path === folder) {
    return { kind: 'level', level };
  }
  return group === undefined ? UNKNOWN : { group, kind: 'group' };
};

const pageOf = (design: Design, path: string): PageOfDesign => {
  const file = fileIn(design, path);
  if (path === '') {
    return { kind: 'start' };
  }
  return file === undefined ? inLevel(design, path) : { file, kind: 'foundation' };
};

/** It shows a screen that is ready, which has all the room of the window. */
const isStage = (page: PageOfDesign): boolean => page.kind === 'screen' && page.screen.isDrawn;

/** What belongs to this page alone. */
const ownOptions = (design: Design, path: string): readonly Option[] => {
  const page = pageOf(design, path);
  if (page.kind === 'screen') {
    const { modes } = page.screen;
    const others = modes
      .filter(({ id }) => id !== OPENED)
      .map(({ answers, id }) => ({ answers: answers.map((answer) => answer.id), id }));
    return [ABOUT_OPTION, ...others, openedOption(modes)];
  }
  return path === SCREENS ? FILTER_OPTIONS : [];
};

/** The options of a page: those of the whole design, which every page keeps, and its own ones. */
const optionsOf = (design: Design, path: string): readonly Option[] => [
  ...design.choices,
  screenOption(design.sizes),
  ...REAL_SIZE_OPTIONS,
  ...ownOptions(design, path),
];

export { isStage, optionsOf, pageOf };
export type { PageOfDesign };
