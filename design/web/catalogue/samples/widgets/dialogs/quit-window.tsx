// Exit the game, asked once: alone, and with a room open behind the menu.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  onClose: nothing,
  onQuit: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'With a room open behind the menu': { given: { inRoom: true } },
  },
};

export { sample };
