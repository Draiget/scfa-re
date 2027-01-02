// What of the units a set of bans takes away. Every unit has a place in one list, as its id alone is not unique in the game.

interface UnitLine {
  readonly faction: number;
  /** What it stands on: land, air, sea, both land and sea, or nothing for an upgrade of a commander. */
  readonly ground: 'air' | 'amphibious' | 'land' | 'sea' | 'upgrade';
  readonly group: string;
  /** The id in the game, by which it is banned. Several upgrades of different factions share one. */
  readonly id: string;
  /** What it is, where its own name stands first. */
  readonly kind: string;
  readonly name: string;
  /** The address of its picture. */
  readonly picture: string;
  /** Mass, energy, health, shield, speed and range. */
  readonly stats: readonly number[];
  /** 1, 2, 3, or 4 for experimental; 0 where it has none. */
  readonly tech: number;
  readonly upgrade: boolean;
}

/** A ban of many units at once, as the game knows it by its key. */
interface PresetBan {
  /** The places of the units that it bans. */
  readonly bans: readonly number[];
  readonly help: string;
  readonly key: string;
  readonly name: string;
}

interface KindRow {
  readonly name: string;
  readonly presets: readonly { readonly key: string; readonly word: string }[];
}

interface KindGroup {
  readonly rows: readonly KindRow[];
  readonly title: string;
}

/** Choices that are made together, by one press. */
interface ChoiceSet {
  readonly keys: readonly string[];
  readonly name: string;
}

interface UnitGroup {
  readonly key: string;
  readonly title: string;
}

interface Source {
  readonly groups: readonly UnitGroup[];
  readonly presets: readonly PresetBan[];
  readonly ready: readonly ChoiceSet[];
  readonly tree: readonly KindGroup[];
  readonly units: readonly UnitLine[];
}

/** What can be banned, with the indexes that save a search through all units. */
interface Catalogue extends Omit<Source, 'groups' | 'presets'> {
  /** The groups, each with the places of its units by faction. */
  readonly groups: readonly (UnitGroup & { readonly places: readonly (readonly number[])[] })[];
  readonly placesOf: ReadonlyMap<string, readonly number[]>;
  readonly presets: ReadonlyMap<string, PresetBan>;
  /** How many units each faction has. */
  readonly totals: readonly number[];
}

/** What is banned now. */
interface Bans {
  readonly count: number;
  /** How many units of each faction are banned. */
  readonly counts: readonly number[];
  /** For each place: 0 allowed, 1 banned by a preset, 2 banned by itself. */
  readonly marks: readonly number[];
}

const BY_PRESET = 1;
const ALONE = 2;
/** The keys by which the game bans a whole faction, in the order of the factions. */
const FACTION_KEYS: readonly string[] = ['UEF', 'AEON', 'CYBRAN', 'SERAPHIM'];

const catalogueOf = ({ groups, presets, ready, tree, units }: Source): Catalogue => {
  const placesOf = new Map<string, number[]>();
  const cells = new Map(groups.map(({ key }) => [key, FACTION_KEYS.map((): number[] => [])]));
  const totals = FACTION_KEYS.map(() => 0);
  for (const [place, { faction, group, id }] of units.entries()) {
    const same = placesOf.get(id);
    if (same === undefined) {
      placesOf.set(id, [place]);
    } else {
      same.push(place);
    }
    cells.get(group)?.[faction]?.push(place);
    totals[faction] = (totals[faction] ?? 0) + 1;
  }
  return {
    groups: groups.map((group) => ({ ...group, places: cells.get(group.key) ?? [] })),
    placesOf,
    presets: new Map(presets.map((preset) => [preset.key, preset])),
    ready,
    totals,
    tree,
    units,
  };
};

const bansOf = ({ placesOf, presets, units }: Catalogue, choices: readonly string[]): Bans => {
  const marks = units.map(() => 0);
  for (const key of choices) {
    for (const place of presets.get(key)?.bans ?? []) {
      marks[place] = BY_PRESET;
    }
  }
  for (const key of choices) {
    for (const place of placesOf.get(key) ?? []) {
      marks[place] = ALONE;
    }
  }
  const counts = FACTION_KEYS.map(() => 0);
  let count = 0;
  for (const [place, mark] of marks.entries()) {
    const faction = units[place]?.faction;
    if (mark > 0 && faction !== undefined) {
      count += 1;
      counts[faction] = (counts[faction] ?? 0) + 1;
    }
  }
  return { count, counts, marks };
};

export { ALONE, BY_PRESET, FACTION_KEYS, bansOf, catalogueOf };
export type { Bans, ChoiceSet, Catalogue, KindGroup, KindRow, PresetBan, Source, UnitGroup, UnitLine };
