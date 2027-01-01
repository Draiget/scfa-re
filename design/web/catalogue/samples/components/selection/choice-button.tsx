// One setting with the value in force, whose list opens by a press.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: {
    choices: [
      { label: texts['players/name'], value: 'name' },
      { chosen: true, label: texts['players/rating'], value: 'rating' },
      { label: texts['players/title'], value: 'title' },
    ],
    label: texts['players/title'],
    onChoose: nothing,
  },
  layout: 'column',
};

export { sample };
