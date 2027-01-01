// Every option of the game for its host, for a guest who reads only, searched, and with the help of one told on a low screen.
import { OPTIONS } from '#catalogue/rooms/windows/rules-data.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: {
    group: 'game',
    onClose: nothing,
    onDefaults: nothing,
    onGroup: nothing,
    onHelp: nothing,
    onLeft: nothing,
    onOnly: nothing,
    onOption: nothing,
    onSearch: nothing,
    options: OPTIONS,
    search: '',
  },
  layout: 'whole',
  scenes: {
    'A guest reads the options': { given: { still: true } },
    'Nothing fits the search': { given: { search: 'zzz' } },
    'Searched for victory': { given: { search: 'victory' } },
    'The help of an option on a low screen': { given: { form: 'flat', told: OPTIONS[0]?.key } },
  },
};

export { sample };
