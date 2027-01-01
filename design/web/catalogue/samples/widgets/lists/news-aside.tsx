// The news at the side, one of them in a game that can be joined.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const items = [
  {
    action: texts['samples/news-join'],
    game: texts['samples/news-sample-game'],
    text: texts['samples/news-sample-text'],
    title: texts['samples/news-sample-title'],
    value: 'tournament',
  },
  {
    text: texts['samples/news-sample-text-2'],
    title: texts['samples/news-sample-title-2'],
    value: 'version',
  },
] as const;

const given = {
  headline: texts['menu/news'],
  items,
  onChoose: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Widest title': { given: { items: [{ ...items[0], title: texts['samples/news-sample-long'] }, items[1]] } },
    'Without a game': { given: { items: [{ ...items[0], action: undefined, game: undefined }, items[1]] } },
  },
};

export { sample };
