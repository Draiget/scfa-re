// The presets that the preview shows, with the picture of each one's map.
import type { JSX } from 'preact';
import { h } from 'preact';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import type { KeptPreset } from '#parts/widgets/dialogs/presets/presets.tsx';
import { MAPS } from './demo-maps.ts';
import type { DemoMap } from './demo-maps.ts';

const pictureOf = ({ smallPicture }: DemoMap): JSX.Element => h(CardPicture, { address: smallPicture });

const maps = [...MAPS.values()].toSorted((one, other) => one.name.localeCompare(other.name));
const mapAt = (index: number): DemoMap => {
  const map = maps[index] ?? maps[0];
  if (map === undefined) {
    throw new TypeError('there is no map');
  }
  return map;
};

/** The presets of the room that the preview opens with: one kept by itself, and three saved by players. */
const PRESETS_DEMO: readonly KeptPreset[] = [
  { map: mapAt(0).name, mods: 'M28AI', name: 'Last game', own: true, picture: pictureOf(mapAt(0)), places: 8 },
  { map: mapAt(1).name, mods: 'M28AI, BrewLAN', name: '4v4 against M28', picture: pictureOf(mapAt(1)), places: 8 },
  { map: mapAt(2).name, mods: 'no mods', name: 'Quick duel', picture: pictureOf(mapAt(2)), places: 2 },
  { map: mapAt(1).name, mods: 'M28AI', name: 'Islands, no nukes', picture: pictureOf(mapAt(1)), places: 8 },
];

export { PRESETS_DEMO };
