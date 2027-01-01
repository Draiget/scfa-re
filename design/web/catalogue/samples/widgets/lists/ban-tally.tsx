// What a set and one unit ban; a whole faction banned; and nothing banned.
import { bansOf } from '#parts/foundations/bans/bans.ts';
import { ALLOWED_DEMO, BANNED_DEMO } from '#catalogue/rooms/demo-bans.ts';
import { CATALOGUE_DEMO } from '#catalogue/rooms/demo-units.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const faction = ['CYBRAN'] as const;

const sample: Sample = {
  given: { ...BANNED_DEMO, onBan: nothing, onUnit: nothing },
  layout: 'column',
  scenes: {
    'A whole faction is banned': { given: { bans: bansOf(CATALOGUE_DEMO, faction), choices: faction } },
    'Nothing is banned': { given: ALLOWED_DEMO },
  },
};

export { sample };
