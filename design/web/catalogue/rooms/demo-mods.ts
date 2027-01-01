// The mods that the preview shows, as the prototype keeps them.
import type { ModLine } from '#parts/widgets/dialogs/mods/mods.tsx';

/** Every mod of the room that the preview opens with: four switched on, three off, one known to cause faults. */
const MODS_DEMO: readonly ModLine[] = [
  { about: 'A strong opponent for every map', kind: 'AI', name: 'M28AI', on: true, size: '4.2 MB' },
  { about: 'Units and buildings for every faction', kind: 'Game', name: 'BrewLAN', on: true, size: '310 MB' },
  { about: 'Shows every build range at once', kind: 'Interface', name: 'Wider Build Rings', on: true, size: '40 KB' },
  { about: 'Fewer spoken warnings', kind: 'Interface', name: 'Quiet Alarms', on: true, size: '12 KB' },
  { about: 'The sun moves at a quarter of its speed', kind: 'Game', name: 'Longer Days', on: false, size: '8 KB' },
  { about: 'Storms slow down aircraft', kind: 'Game', name: 'Heavy Weather', on: false, size: '2.1 MB' },
  {
    about: 'The first recordings of the advisers',
    bad: true,
    kind: 'Interface',
    name: 'Old Voices',
    on: false,
    size: '86 MB',
  },
];

export { MODS_DEMO };
