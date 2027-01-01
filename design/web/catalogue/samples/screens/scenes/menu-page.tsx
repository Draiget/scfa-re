// Where the blocks of the main menu stand, each block as its name alone. The screen "Main menu" shows them filled.
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  aside: h('p', {}, 'The chosen one'),
  bar: h('p', {}, 'Bar'),
  behind: h('p', {}, 'Battle'),
  foot: h('p', {}, 'Foot'),
  main: h('p', {}, 'The ways to play, or a list'),
  onReturn: nothing,
  shows: 'list',
} as const;

const sample: Sample = {
  given,
  layout: 'whole',
  scenes: { 'The battle watched alone': { given: { shows: 'console', watching: true } } },
};

export { sample };
