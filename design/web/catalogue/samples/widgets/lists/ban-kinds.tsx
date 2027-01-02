// The kinds with a set banned and one that the player kept; the name of a new set is asked for; and all allowed, with no set kept.
import { ALLOWED_DEMO, BANNED_DEMO, KEPT_DEMO } from '#catalogue/rooms/demo-bans.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  control: { name: 'No nukes', role: 'button' },
  given: {
    ...BANNED_DEMO,
    onBan: nothing,
    onDrop: nothing,
    onKeep: nothing,
    onName: nothing,
    onReady: nothing,
    onSet: nothing,
    onUnname: nothing,
    sets: KEPT_DEMO,
  },
  layout: 'whole',
  scenes: {
    'A set gets its name': { given: { naming: true } },
    'Nothing is banned or kept': { given: { ...ALLOWED_DEMO, sets: [] } },
  },
};

export { sample };
