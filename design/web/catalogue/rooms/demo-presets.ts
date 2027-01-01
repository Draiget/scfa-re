// The presets that the preview shows, with the picture of each one's map.
import type { JSX } from 'preact';
import { h } from 'preact';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { KeptPreset } from '#parts/widgets/dialogs/presets/presets.tsx';
import { mapOf } from './over/shown-maps.ts';

/** A kept preset, and the map that the room gets by it. */
interface DemoPreset extends KeptPreset {
  readonly mapId: string;
}

/** What the map says of a preset. */
type OfMap = Pick<DemoPreset, 'map' | 'mapId' | 'picture' | 'places'>;

const pictureOf = (address: string): JSX.Element => h(CardPicture, { address });

const ofMap = (mapId: string): OfMap => {
  const { name, places, smallPicture } = mapOf(mapId);
  return { map: name, mapId, picture: pictureOf(smallPicture), places: places.length };
};

/** The presets of the room that the preview opens with: one kept by itself, and three saved by players. */
const PRESETS_DEMO: readonly DemoPreset[] = [
  { ...ofMap('alpha-7-quarantine'), mods: 'M28AI', name: 'Last game', own: true },
  { ...ofMap('setons-clutch'), mods: 'M28AI, BrewLAN', name: '4v4 against M28' },
  { ...ofMap('azalea-gardens'), mods: 'no mods', name: 'Quick duel' },
  { ...ofMap('alpha-7-quarantine'), mods: 'M28AI', name: 'Islands, no nukes' },
];

/** The presets as the room opens with them: one in use, as it was kept. */
const FIRST_PRESETS = { changed: false, inUse: texts['presets/sample'], kept: PRESETS_DEMO } as const;

export { FIRST_PRESETS, PRESETS_DEMO, ofMap };
export type { DemoPreset };
