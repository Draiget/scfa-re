// The bar at the top of the menu, signed in and out, with notices and a room behind it.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const sections = [
  { label: texts['samples/play'], sign: 'play', value: 'play' },
  { label: texts['players/chat'], sign: 'chat', value: 'chat' },
  { label: texts['samples/leaderboards'], sign: 'trophy', value: 'ranks' },
  { label: texts['samples/replays'], sign: 'film', value: 'replays' },
  { label: texts['samples/vault'], sign: 'box', value: 'vault' },
  { label: texts['samples/units'], sign: 'units', value: 'units' },
] as const;
const asides = [
  { label: texts['menu/news'], sign: 'news', value: 'news' },
  { label: texts['samples/changelog'], sign: 'book', value: 'changelog' },
  { label: texts['samples/report-bug'], sign: 'bug', value: 'bug' },
  { label: texts['samples/settings'], sign: 'cog', value: 'options' },
] as const;

const given = {
  aside: '',
  asides,
  faction: 'uef',
  name: texts['samples/player'],
  notices: 3,
  onAccount: nothing,
  onAside: nothing,
  onBack: nothing,
  onBell: nothing,
  onHome: nothing,
  onMore: nothing,
  onQuit: nothing,
  onSection: nothing,
  rating: 1240,
  section: 'play',
  sections,
  version: '2026.12',
} as const;

const sample: Sample = {
  control: { name: texts['players/chat'], role: 'button' },
  given,
  layout: 'column',
  scenes: {
    'Many notices': { given: { notices: 120 } },
    'Room behind': { given: { room: true } },
    'Signed out': { given: { rating: undefined } },
    'Widest name': { given: { name: texts['samples/long-player'] } },
  },
};

export { sample };
