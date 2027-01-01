// Leave the room, asked once: as a guest, and as the host who takes the room with him.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  hosts: false,
  onClose: nothing,
  onLeave: nothing,
  others: 3,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Hosting the room': { given: { hosts: true } },
  },
};

export { sample };
