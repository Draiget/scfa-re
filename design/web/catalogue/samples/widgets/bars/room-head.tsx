// The head of the room: its title and host, its tags, and the buttons of a preset.
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  layout: 'column',
  scenes: {
    Skirmish: { given: { host: undefined, kind: 'skirmish', title: undefined } },
    'With password and friends': { given: { friends: true, password: true } },
  },
};

export { sample };
