// Every unit and upgrade of the game and every preset of bans, as the game has them: the records of units/ and bans/.
import { catalogueOf } from '#parts/foundations/bans/bans.ts';
import type { ChoiceSet, PresetBan, UnitGroup, UnitLine } from '#parts/foundations/bans/bans.ts';
import { TREE_DEMO } from './demo-unit-tree.ts';

/** [id, name, kind, faction, tech, upgrade, ground, stats] as a record keeps it. */
type UnitRow = readonly [string, string, string, number, number, number, string, readonly number[]];

/** [key, name, help, the places of the units it bans in the assembled units] as a record keeps it. */
type BanRow = readonly [string, string, string, string];

interface UnitFile {
  readonly units: readonly UnitRow[];
}

interface BanFile {
  readonly bans: readonly BanRow[];
}

const unitFiles = import.meta.glob<UnitFile>('./units/*.json', { eager: true, import: 'default' });
const banFiles = import.meta.glob<BanFile>('./bans/*.json', { eager: true, import: 'default' });

const sortedFiles = <Entry>(files: Readonly<Record<string, Entry>>): readonly (readonly [string, Entry])[] =>
  Object.entries(files).toSorted(([one], [other]) => one.localeCompare(other));

const groupOf = (path: string): string => path.slice(path.lastIndexOf('/') + 1, -'.json'.length).toUpperCase();

interface UnitRecord {
  readonly group: string;
  readonly row: UnitRow;
}

const unitRecords: readonly UnitRecord[] = sortedFiles(unitFiles).flatMap(([path, file]) =>
  file.units.map((row) => ({ group: groupOf(path), row })),
);

/** What a record calls the ground of a unit. An upgrade has none. */
const GROUNDS: Readonly<Record<string, UnitLine['ground']>> = {
  air: 'air',
  amph: 'amphibious',
  land: 'land',
  sea: 'sea',
};

/** Every unit and upgrade of the game, in the order of its records. Its picture lies beside the preview and in no commit. */
const UNITS_DEMO: readonly UnitLine[] = unitRecords.map(
  ({ group, row: [id, name, kind, faction, tech, upgrade, ground, stats] }) => ({
    faction,
    ground: GROUNDS[ground] ?? 'upgrade',
    group,
    id,
    kind,
    name,
    picture: `${import.meta.env.BASE_URL}units/${group.toLowerCase()}-${String(faction)}-${id}.webp`,
    stats,
    tech,
    upgrade: upgrade === 1,
  }),
);

/** Every preset of bans of the game, with the units it bans, by their places. */
const PRESETS_DEMO: readonly PresetBan[] = sortedFiles(banFiles)
  .flatMap(([, file]) => file.bans)
  .map(([key, name, help, at]) => ({
    bans: at.split(',').map(Number),
    help,
    key,
    name,
  }));

/** The ready sets of bans, as the game offers them. */
const READY_DEMO: readonly ChoiceSet[] = [
  { keys: ['NUKET3ML', 'NUKENAVAL', 'NUKET4ML', 'BILLY'], name: 'No nukes' },
  { keys: ['T3ARTY', 'T4ARTY', 'NUKET4ML', 'PARAGON', 'SATELLITE'], name: 'No game enders' },
  { keys: ['T2', 'T3', 'T4', 'SUPCOMS'], name: 'Tech 1 only' },
  { keys: ['T3', 'T4', 'SUPCOMS'], name: 'Up to tech 2' },
  { keys: ['AIR', 'NAVAL'], name: 'Land war' },
  { keys: ['TELE', 'BILLY', 'SNIPES_BOTS', 'SNIPES_LAND'], name: 'No cheap tricks' },
];

/** The groups of the units in the middle panel. */
const GROUPS_DEMO: readonly UnitGroup[] = [
  { key: 'CONSTRUCT', title: 'Factories and engineers' },
  { key: 'LAND', title: 'Land' },
  { key: 'AIR', title: 'Air' },
  { key: 'NAVAL', title: 'Naval' },
  { key: 'DEFENSES', title: 'Defences and weapons' },
  { key: 'ECONOMIC', title: 'Economy' },
  { key: 'SUPPORT', title: 'Shields, radar, walls' },
  { key: 'ACU', title: 'Commander upgrades' },
  { key: 'SCU', title: 'Support commander' },
  { key: 'CIVILIAN', title: 'Civilian' },
];

/** All that can be banned. */
const CATALOGUE_DEMO = catalogueOf({
  groups: GROUPS_DEMO,
  presets: PRESETS_DEMO,
  ready: READY_DEMO,
  tree: TREE_DEMO,
  units: UNITS_DEMO,
});

export { CATALOGUE_DEMO };
