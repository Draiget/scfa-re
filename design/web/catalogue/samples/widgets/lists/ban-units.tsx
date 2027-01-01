// Every unit and upgrade with some of them banned; all allowed; and a name that no unit has.
import { ALLOWED_DEMO, BANNED_DEMO } from '#catalogue/rooms/demo-bans.ts';
import { ALL } from '#parts/widgets/lists/ban-units/seen.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  control: { name: 'Any tech', role: 'button' },
  given: {
    ...BANNED_DEMO,
    filters: ALL,
    onBan: nothing,
    onFilter: nothing,
    onGroup: nothing,
    onUnit: nothing,
    size: 'middle',
  },
  layout: 'whole',
  scenes: {
    'No unit has this name': { given: { filters: { ...ALL, find: 'zzz' } } },
    'Nothing is banned': { given: ALLOWED_DEMO },
  },
};

export { sample };
