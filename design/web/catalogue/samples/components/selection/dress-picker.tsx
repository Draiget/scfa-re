// The signs alone in the foot line, and with their names over the page.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = { dress: 'uef', onDress: nothing, onOwn: nothing } as const;

const sample: Sample = {
  control: { name: filled(texts['menu/look'], { faction: texts['factions/aeon'] }), role: 'button' },
  given,
  layout: 'column',
  scenes: {
    'Over the page': { given: { kind: 'grid', own: true } },
  },
};

export { sample };
