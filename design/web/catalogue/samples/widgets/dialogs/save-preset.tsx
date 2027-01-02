// The present setup under a new name; the name of the preset in use being renamed; and a name already taken.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  map: texts['samples/map'],
  name: 'New preset',
  onClose: nothing,
  onName: nothing,
  onSubmit: nothing,
  players: 8,
  taken: false,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A name already taken': { given: { name: texts['presets/sample'], taken: true } },
    'Renaming refused': { given: { name: texts['presets/sample'], taken: true, was: texts['presets/sample'] } },
    'Renaming the preset in use': { given: { name: texts['presets/sample'], was: texts['presets/sample'] } },
    'Without a name': { given: { name: '' } },
  },
};

export { sample };
