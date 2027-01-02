// Which units the filters leave, as their places by group and faction.
import type { Bans, Catalogue, UnitGroup } from '#parts/foundations/bans/bans.ts';
import { FACTIONS, fullNameOf } from '#parts/foundations/bans/names.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';

interface Filters {
  /** Without it: all factions. */
  readonly faction: Faction | undefined;
  readonly find: string;
  readonly onlyBanned: boolean;
  /** 0: any. */
  readonly tech: number;
}

interface SeenGroup extends UnitGroup {
  /** The places of all its units that are seen. */
  readonly all: readonly number[];
  /** The same by faction, one list for each column. */
  readonly columns: readonly { readonly faction: Faction; readonly places: readonly number[] }[];
}

/** All units. */
const ALL: Filters = { faction: undefined, find: '', onlyBanned: false, tech: 0 };

/** The factions that have a column. */
const columnsOf = ({ faction }: Filters): readonly Faction[] => (faction === undefined ? FACTIONS : [faction]);

const seenIn = ({ groups, units }: Catalogue, { marks }: Bans, filters: Filters): readonly SeenGroup[] => {
  const { find, onlyBanned, tech } = filters;
  const words = find.toLowerCase();
  const isSeen = (place: number): boolean => {
    const unit = units[place];
    return (
      unit !== undefined &&
      (tech === 0 || unit.tech === tech) &&
      (!onlyBanned || marks[place] !== 0) &&
      (words === '' || `${fullNameOf(unit)} ${unit.id}`.toLowerCase().includes(words))
    );
  };
  return groups.flatMap(({ key, places, title }) => {
    const columns = columnsOf(filters).map((faction) => ({
      faction,
      places: (places[FACTIONS.indexOf(faction)] ?? []).filter((place) => isSeen(place)),
    }));
    const all = columns.flatMap((column) => column.places);
    return all.length === 0 ? [] : [{ all, columns, key, title }];
  });
};

export { ALL, columnsOf, seenIn };
export type { Filters, SeenGroup };
