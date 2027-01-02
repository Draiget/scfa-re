// Where the blocks of the room stand on a screen of each form, each block as its name alone. The screen "Room" shows them
// Filled.
import { h } from 'preact';
import type { Sample } from '#catalogue/sample.ts';

const blocks = {
  chat: h('p', {}, 'Chat'),
  foot: h('p', {}, 'Foot'),
  head: h('p', {}, 'Head'),
  map: h('p', {}, 'About the map'),
  picture: h('p', {}, 'Map'),
  players: h('p', {}, 'Players'),
  preset: h('p', {}, 'Preset'),
  rules: [
    h('p', { key: 'options' }, 'Game options'),
    h('p', { key: 'mods' }, 'Mods'),
    h('p', { key: 'units' }, 'Unit restrictions'),
  ],
  ways: h('p', {}, 'Ways'),
};

const sample: Sample = {
  // A part is chosen on a flat screen, and only on a square one the chat has room for more lines than six.
  follows: ({ talk }) => (talk === 'low' ? {} : { form: 'square' }),
  given: { ...blocks, form: 'flat' },
  layout: 'whole',
};

export { sample };
