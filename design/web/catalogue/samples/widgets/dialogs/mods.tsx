// Every mod with four switched on; only the switched-on ones shown; and a kind with none of it.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';
import { MODS_DEMO } from '#catalogue/rooms/demo-mods.ts';

const given = {
  chosen: 'M28AI',
  kind: 'all',
  mods: MODS_DEMO,
  onAllOff: nothing,
  onChoose: nothing,
  onClose: nothing,
  onKind: nothing,
  onLeft: nothing,
  onToggle: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'whole',
  scenes: {
    'A mod known to cause faults': { given: { chosen: 'Old Voices' } },
    'No mod of this kind': { given: { kind: 'Game', mods: [MODS_DEMO[0]] } },
    'Only the switched-on ones': { given: { kind: 'on' } },
  },
};

export { sample };
