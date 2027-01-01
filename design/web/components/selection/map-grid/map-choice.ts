// A map that can be chosen, and which maps the filters and the search leave.
import type { Find, Spot } from '#parts/components/data-display/map-sketch/map-sketch.tsx';

interface ShownMap {
  readonly finds: readonly Find[];
  /** The map's own name for it, by which it is taken. */
  readonly id: string;
  /** Whether it comes with the game or was made by a player. */
  readonly kind: 'custom' | 'official';
  readonly name: string;
  /** The address of its small picture. */
  readonly picture: string;
  /** The side of the map, in kilometres. */
  readonly size: number;
  /** Where the player of each place begins, in the order of the places. */
  readonly starts: readonly Spot[];
}

/** What the maps are narrowed by. */
interface MapFilter {
  /** Only maps with the marks that an AI goes by. */
  readonly ai: boolean;
  readonly kind: 'all' | ShownMap['kind'];
  /** Also the versions that a newer one has replaced. */
  readonly older: boolean;
  /** How many places it must have, 0 for any number. */
  readonly places: number;
  /** How long its side must be in kilometres, 0 for any size. */
  readonly size: number;
}

/** How many places a map can be narrowed to, 0 for any number. */
const PLACES: readonly string[] = ['0', '2', '4', '6', '8', '10', '12', '16'];
/** The sizes in kilometres that a map can be narrowed to, 0 for any size. */
const SIZES: readonly string[] = ['0', '5', '10', '20', '40', '80'];

const NO_FILTER: MapFilter = { ai: false, kind: 'all', older: false, places: 0, size: 0 };

const activeIn = (filter: MapFilter): number =>
  [filter.ai, filter.kind !== 'all', filter.older, filter.places > 0, filter.size > 0].filter(Boolean).length;

const fits = ({ kind, places, size }: MapFilter, map: ShownMap): boolean =>
  (places === 0 || map.starts.length === places) &&
  (size === 0 || map.size === size) &&
  (kind === 'all' || map.kind === kind);

/** The maps that are left, in the order that they came in. */
const narrowed = (maps: readonly ShownMap[], filter: MapFilter, search: string): readonly ShownMap[] => {
  const words = search.trim().toLowerCase();
  return maps.filter((map) => fits(filter, map) && map.name.toLowerCase().includes(words));
};

export { NO_FILTER, PLACES, SIZES, activeIn, narrowed };
export type { MapFilter, ShownMap };
