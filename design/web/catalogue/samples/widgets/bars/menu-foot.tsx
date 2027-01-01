// The line at the bottom of the menu, in each state of the link.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  dress: 'uef',
  onDress: nothing,
  onServer: nothing,
  onWatch: nothing,
  online: 1284,
  server: texts['menu/server-name'],
  version: '2026.12',
} as const;

const sample: Sample = {
  control: { name: filled(texts['menu/look'], { faction: texts['factions/aeon'] }), role: 'button' },
  given,
  layout: 'column',
  scenes: {
    'Aeon look': { given: { dress: 'aeon' } },
    Connecting: { given: { link: 'connecting' } },
    Failed: { given: { link: 'failed' } },
    'Signed out': { given: { link: 'signed-out' } },
    Watching: { given: { watching: true } },
    'Without players online': { given: { online: undefined } },
  },
};

export { sample };
