// The friends who can be asked in: one already asked, one away, and a search that fits nobody.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  friends: [
    { here: true, name: 'Saltwind', where: 'On Steam' },
    { asked: true, here: true, name: 'oldtimer_44', where: 'Plays Open Palms' },
  ],
  onChange: nothing,
  onClose: nothing,
  onCopy: nothing,
  onInvite: nothing,
  value: '',
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A friend offline': { given: { friends: [{ here: false, name: 'Saltwind', where: 'Offline' }] } },
    'No friend fits the search': { given: { friends: [], value: 'Nope' } },
  },
};

export { sample };
