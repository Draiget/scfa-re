// This room as its host writes it, and as a guest reads it with friends only.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  host: 'SergiusDu',
  onClose: nothing,
  onFriends: nothing,
  onPassword: nothing,
  onRange: nothing,
  onRules: nothing,
  onSave: nothing,
  onTitle: nothing,
  password: '',
  range: texts['room/range'],
  rules: 'Teams are fixed, with no rush at the start',
  title: texts['room/name'],
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A guest reads the facts': { given: { guest: true } },
    'Friends only, and no rules written': { given: { friends: true, rules: '' } },
    'Without a title': { given: { title: '' } },
  },
};

export { sample };
