// Every option of the game for its host, for a guest who reads only, and searched.
import { OPTIONS } from '#catalogue/rooms/windows/rules-data.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { onClose: nothing, onDefaults: nothing, onLeft: nothing, onOption: nothing, options: OPTIONS },
  layout: 'whole',
  scenes: {
    'A guest reads the options': { given: { still: true } },
    'Nothing fits the search': { given: { search: 'zzz' } },
    'Searched for victory': { given: { search: 'victory' } },
  },
};

export { sample };
