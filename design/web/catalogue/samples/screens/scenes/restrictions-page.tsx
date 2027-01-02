// The whole page with a set banned; on a laptop; while the name of a new set is asked for; and all allowed.
import { ALLOWED_DEMO, BANNED_DEMO, KEPT_DEMO } from '#catalogue/rooms/demo-bans.ts';
import { ALL } from '#parts/widgets/lists/ban-units/seen.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: {
    ...BANNED_DEMO,
    filters: ALL,
    onAllow: nothing,
    onApply: nothing,
    onBan: nothing,
    onClose: nothing,
    onDrop: nothing,
    onFilter: nothing,
    onGroup: nothing,
    onKeep: nothing,
    onLeft: nothing,
    onList: nothing,
    onName: nothing,
    onReady: nothing,
    onSet: nothing,
    onUnit: nothing,
    onUnname: nothing,
    sets: KEPT_DEMO,
  },
  layout: 'whole',
  scenes: {
    'A laptop has a button for what is banned': { given: { form: 'small' } },
    'A set gets its name': { given: { naming: true } },
    'Nothing is banned': { given: ALLOWED_DEMO },
  },
};

export { sample };
