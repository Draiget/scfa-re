// The filters of the list of games, with the kinds where the list is narrow.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  filters: [
    { id: 'open', on: true },
    { id: 'fits', on: false },
    { id: 'unlocked', on: false },
    { id: 'friends', on: true },
    { id: 'have', on: false },
    { id: 'plain', on: false },
  ],
  kind: 'all',
  kinds: [{ value: 'all' }, { value: 'faf' }, { value: 'client-server' }],
  onClear: nothing,
  onClose: nothing,
  onKind: nothing,
  onToggle: nothing,
  shown: 3,
  total: 8,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Nothing lets a game through': { given: { shown: 0 } },
    'With the kinds, where the list has no room for them': { given: { showKinds: true } },
  },
};

export { sample };
