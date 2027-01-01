// How this computer reaches the others: direct and through a relay, linking again, and a link that is gone.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  links: [
    { kind: 'direct', name: 'SergiusDu', ping: 41 },
    { kind: 'relay', name: 'M3RT1N99', ping: 212 },
    { kind: 'direct', name: 'WinoGarcia', ping: 54 },
  ],
  onClose: nothing,
  onRelink: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'A link is gone, another is being made': {
      given: {
        links: [
          { kind: 'failed', name: 'M3RT1N99' },
          { kind: 'joining', name: 'WinoGarcia' },
        ],
      },
    },
    'Over Steam and through a relay': {
      given: {
        links: [
          { kind: 'relay', name: 'Draiget', ping: 188 },
          { kind: 'steam', name: 'SergiusDu', ping: 63 },
        ],
      },
    },
  },
};

export { sample };
