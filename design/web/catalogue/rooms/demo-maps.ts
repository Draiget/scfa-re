// The maps that the preview shows: one record for each in maps/, and its picture, taken by our own game from above.
// A further map is a further record and its picture; nothing here names it.
import type { Find } from '#parts/widgets/maps/map-picture/map-picture.tsx';

interface Spot {
  readonly x: number;
  readonly y: number;
}

/** What a file in maps/ holds. Each spot is a share of the map from its upper left corner. */
interface MapRecord {
  readonly hydrocarbon: readonly Spot[];
  readonly mass: readonly Spot[];
  readonly name: string;
  /** Where the player of each place begins, in the order of the places. */
  readonly places: readonly Spot[];
  /** How long an edge of the map is, in kilometres. */
  readonly size: number;
}

interface DemoMap extends MapRecord {
  readonly finds: readonly Find[];
  /** The address of its picture, large enough for the room. */
  readonly picture: string;
  /** The address of its small picture, for a card, a line or a small square. */
  readonly smallPicture: string;
}

const records = import.meta.glob<MapRecord>('./maps/*.json', { eager: true, import: 'default' });
const pictures = import.meta.glob<string>('../../../../docs/images/maps/*.avif', {
  eager: true,
  import: 'default',
  query: '?url',
});
const smallPictures = import.meta.glob<string>('../../../../docs/images/maps/*-640.avif', {
  eager: true,
  import: 'default',
  query: '?url',
});

const findsOf = ({ hydrocarbon, mass }: MapRecord): readonly Find[] => [
  ...mass.map((spot): Find => ({ kind: 'mass', ...spot })),
  ...hydrocarbon.map((spot): Find => ({ kind: 'hydrocarbon', ...spot })),
];

const pictureOf = (globbed: Readonly<Record<string, string>>, file: string, width: number): string => {
  const url = Object.entries(globbed).find(([name]) => name.endsWith(`/${file}-${String(width)}.avif`))?.[1];
  if (url === undefined) {
    throw new TypeError(`${file} has no ${String(width)} picture in docs/images/maps`);
  }
  return url;
};

/** The widths of the pictures in docs/images/maps. */
const LARGE = 2560;
const SMALL = 640;

const mapOf = (file: string, record: MapRecord): DemoMap => ({
  ...record,
  finds: findsOf(record),
  picture: pictureOf(pictures, file, LARGE),
  smallPicture: pictureOf(smallPictures, file, SMALL),
});

/** The maps by the names of their files. */
const MAPS: ReadonlyMap<string, DemoMap> = new Map(
  Object.entries(records).map(([path, record]) => {
    const file = path.slice('./maps/'.length, -'.json'.length);
    return [file, mapOf(file, record)];
  }),
);

/** The map that the room is opened with. */
const FIRST = 'setons-clutch';

const firstMap = (): DemoMap => {
  const map = MAPS.get(FIRST);
  if (map === undefined) {
    throw new TypeError(`there is no map ${FIRST}`);
  }
  return map;
};

const DEMO_MAP = firstMap();

const byPlaces = [...MAPS.values()].toSorted(
  (one, other) => one.places.length - other.places.length || one.name.localeCompare(other.name),
);

/**
 * The map for a count of places: the nearest one with at least that many. At the first map's own count
 * The first map itself stands, so the room as it opens keeps its map. Beyond every map: the largest.
 */
const mapForPlaces = (places: number): DemoMap => {
  const chosen = byPlaces.find((map) => map.places.length >= places) ?? byPlaces.at(-1);
  if (chosen === undefined) {
    throw new TypeError('there is no map');
  }
  return byPlaces.find((map) => map.places.length === chosen.places.length && map === DEMO_MAP) ?? chosen;
};

export { DEMO_MAP, MAPS, mapForPlaces };
export type { DemoMap };
