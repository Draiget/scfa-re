// The ways to play on the first page, the first one lit.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const ways = [
  { label: texts['menu/custom-games'], note: texts['menu/open-games'], sign: 'globe', value: 'games' },
  { label: texts['samples/matchmaking'], note: texts['samples/match-note'], sign: 'wait', value: 'match' },
  { label: texts['samples/campaign'], note: texts['samples/campaign-note'], sign: 'flag', value: 'campaign' },
  { label: texts['samples/training'], note: texts['samples/training-note'], sign: 'school', value: 'training' },
  { label: texts['samples/skirmish'], note: texts['samples/skirmish-note'], sign: 'ai', value: 'skirmish' },
  { label: texts['samples/load-skirmish'], note: texts['samples/saved-games-note'], sign: 'load', value: 'saves' },
  { label: texts['samples/lan'], note: texts['samples/lan-note'], sign: 'lan', value: 'lan' },
] as const;

const given = {
  faction: 'uef',
  name: texts['samples/player'],
  onChoose: nothing,
  ways,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Cybran look': { given: { faction: 'cybran' } },
    'Widest name': { given: { name: texts['samples/long-player'] } },
  },
};

export { sample };
