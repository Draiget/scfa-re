// The sorts of a list, one of them in force.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const choices = [
  { label: texts['players/name'], value: 'name' },
  { chosen: true, label: texts['players/rating'], value: 'rating' },
  { label: texts['players/title'], value: 'title' },
] as const;

const withNotes = [
  { label: texts['players/name'], note: texts['samples/player'], value: 'name' },
  { chosen: true, label: texts['players/rating'], value: 'rating' },
] as const;

const sample: Sample = {
  control: { name: texts['players/title'], role: 'menuitemradio' },
  given: { choices, label: texts['players/title'], onChoose: nothing },
  layout: 'column',
  scenes: {
    'With a note under a label': { given: { choices: withNotes, label: texts['players/title'], onChoose: nothing } },
  },
};

export { sample };
