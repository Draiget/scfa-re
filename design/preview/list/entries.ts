// The list of all pages, made from the facts of the design: groups, and in them pages that can have pages below.
import type { Design, Level, Meaning, ShownScreen } from '#preview/design.ts';
import { stateOf } from '#preview/screen/state/state-of-screen.ts';
import type { StateOfScreen } from '#preview/screen/state/state-of-screen.ts';

interface Entry {
  /** The address of its page; what only gathers others has none. */
  readonly path?: string;
  /** Unlike any other in the list. */
  readonly key: string;
  readonly name: string;
  readonly entries: readonly Entry[];
  /** It only gathers others; what they have in common, in one sentence. */
  readonly common?: string;
  /** It lies over the page that it is below, and is opened there. */
  readonly isWindow?: boolean;
  /** How far a screen is. */
  readonly state?: StateOfScreen | undefined;
}

/** What a design has pages of. */
type Pages = Pick<Design, 'foundations' | 'levels' | 'parts' | 'screens'>;

const SCREENS = 'screens';
const SECTION = 'section';
const WINDOW = 'window';
const FOUNDATIONS = 'foundations';

const named = (folder: string, { id, name }: Meaning & { readonly name: string }): Entry => ({
  entries: [],
  key: `${folder}/${id}`,
  name,
  path: `${folder}/${id}`,
});

/** A screen that is not in a section of the game belongs to the first one; each section stands beside it. */
const screenEntries = (screens: readonly ShownScreen[]): readonly Entry[] => {
  const below = Map.groupBy(screens, ({ from }) => from);
  const entryOf = (screen: ShownScreen): Entry => ({
    ...named(SCREENS, screen),
    ...(screen.kind === SECTION ? { common: screen.says } : {}),
    entries: (below.get(screen.id) ?? []).filter(({ kind }) => kind !== SECTION).map((one) => entryOf(one)),
    isWindow: screen.kind === WINDOW,
    state: stateOf(screen),
  });
  const first = screens.filter(({ from }) => from === undefined);
  return [...first, ...screens.filter(({ kind }) => kind === SECTION)].map((one) => entryOf(one));
};

/** The groups of a level in the order of the source, and in them its parts. */
const groupEntries = ({ groups, id: level }: Level, { parts }: Pages): readonly Entry[] =>
  groups.map(({ id, name, says }) => ({
    common: says,
    entries: parts.filter((part) => part.level === level && part.group === id).map((part) => named(level, part)),
    key: `${level}/${id}`,
    name,
    path: `${level}/${id}`,
  }));

/** The groups of the foundations, and in them their files; those with something in common stand together. */
const foundationEntries = ({ foundations }: Pages): readonly Entry[] =>
  foundations.map(({ id, members, name, says }) => {
    const folder = `${FOUNDATIONS}/${id}`;
    const entries = [...Map.groupBy(members, ({ subgroup }) => subgroup)].flatMap(
      ([subgroup, own]): readonly Entry[] => {
        const files = own.map((member) => named(folder, member));
        return subgroup === undefined
          ? files
          : [{ common: '', entries: files, key: `${folder}:${subgroup}`, name: subgroup }];
      },
    );
    return { common: says, entries, key: folder, name, path: folder };
  });

const insideOf = (level: Level, design: Pages): readonly Entry[] => {
  if (level.id === SCREENS) {
    return screenEntries(design.screens);
  }
  return level.id === FOUNDATIONS ? foundationEntries(design) : groupEntries(level, design);
};

/** The levels in the order of the source. One in which nothing stands yet is there too. */
const entriesOf = (design: Pages): readonly Entry[] =>
  design.levels.map((level) => ({
    common: level.says,
    entries: insideOf(level, design),
    key: level.id,
    name: level.name,
    path: level.id,
  }));

export { FOUNDATIONS, SCREENS, SECTION, WINDOW, entriesOf };
export type { Entry, Pages };
