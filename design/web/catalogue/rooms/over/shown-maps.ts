// The maps of the preview as the choice of maps shows them.
import type { ShownMap } from '#parts/components/selection/map-grid/map-choice.ts';
import { DEMO_MAP, MAPS } from '#catalogue/rooms/demo-maps.ts';
import type { DemoMap } from '#catalogue/rooms/demo-maps.ts';

/** The maps among those of the preview that come with the game. */
const OFFICIAL = /^(?:Setons?\b|Open Palms)/u;

const kindOf = ({ name }: Pick<DemoMap, 'name'>): ShownMap['kind'] => (OFFICIAL.test(name) ? 'official' : 'custom');

/** The maps that were played last, the newest first. The others follow in the order of their names. */
const PLAYED = [
  "Seton's Clutch",
  'Alpha 7 Quarantine',
  'Arctic Refuge',
  'Vya-3 Protectorate',
  'Adaptive Hilly Plateau',
  'Debris',
  'Rotun',
  'Open Palms',
  'The Dark Heart',
  'DualGap Adaptive',
  'Azalea Gardens',
  'Serenity Reef 5v5',
];
const rankOf = (name: string): number => (PLAYED.includes(name) ? PLAYED.indexOf(name) : PLAYED.length);

const SHOWN_MAPS: readonly ShownMap[] = [...MAPS]
  .toSorted(([, one], [, other]) => rankOf(one.name) - rankOf(other.name) || one.name.localeCompare(other.name))
  .map(([id, map]) => ({
    finds: map.finds,
    id,
    kind: kindOf(map),
    name: map.name,
    picture: map.smallPicture,
    size: map.size,
    starts: map.places,
  }));

const mapOf = (id: string): DemoMap => MAPS.get(id) ?? DEMO_MAP;

const idOf = (map: DemoMap): string => [...MAPS].find(([, one]) => one === map)?.[0] ?? '';

export { SHOWN_MAPS, idOf, kindOf, mapOf };
