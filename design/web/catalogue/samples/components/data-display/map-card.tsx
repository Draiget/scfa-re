// A map as a tile, with its picture, and chosen.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { name: texts['samples/game-map'], onChoose: nothing, picture: h('span', {}), places: 8, size: 20 },
  layout: 'column',
  scenes: { Chosen: { given: { chosen: true } } },
};

export { sample };
