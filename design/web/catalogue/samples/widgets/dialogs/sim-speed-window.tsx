// How fast a computer computes: keeping up, falling behind, being measured again, and another player's computer.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  cpu: 96,
  falls: 0,
  name: 'Draiget',
  onClose: nothing,
  onMeasure: nothing,
  slowest: 5,
  slowestName: 'M3RT1N99',
  slowestSpeed: 'slow',
  speed: 'fast',
  tests: 12,
  usual: 8,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Another player, falling behind': {
      given: {
        cpu: 214,
        falls: 3,
        name: 'M3RT1N99',
        slowest: -1,
        slowestName: 'M3RT1N99',
        speed: 'slow',
        usual: 3,
      },
    },
    'Falling behind at times': { given: { falls: 1, mine: true, slowest: 1, speed: 'dips', usual: 5 } },
    'Measuring this PC': { given: { measuring: true, mine: true, step: 2 } },
    'This PC': { given: { mine: true } },
  },
};

export { sample };
