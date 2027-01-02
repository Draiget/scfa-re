// What can be chosen where a room is opened.
import { texts } from '#parts/foundations/tokens/tokens.ts';

const WHERE = [
  { label: texts['samples/where-faf'], value: 'faf-forever' },
  { label: texts['samples/where-faf-steam'], value: 'faf-over-steam' },
  { label: texts['samples/where-client-server'], value: 'client-server' },
  { label: texts['samples/where-my-pc'], value: 'my-pc' },
  { label: texts['samples/where-room'], value: 'room' },
] as const;

const GAMES = [
  { label: texts['samples/where-faf'], value: 'fa-forever' },
  { label: texts['samples/mod-faf-beta'], value: 'faf-beta' },
  { label: texts['samples/mod-faf-develop'], value: 'faf-develop' },
  { label: texts['samples/mod-nomads'], value: 'nomads' },
] as const;

const WHO = [
  { label: texts['samples/everyone'], value: 'everyone' },
  { label: texts['samples/friends-only'], value: 'friends-only' },
] as const;

const PLAYERS = [
  { label: '2', value: '2' },
  { label: '4', value: '4' },
  { label: '8', value: '8' },
  { label: '16', value: '16' },
] as const;

const REGIONS = [
  { label: texts['samples/region-nearest'], value: 'nearest' },
  { label: texts['samples/region-europe'], value: 'europe' },
  { label: texts['samples/region-america'], value: 'america' },
  { label: texts['samples/region-asia'], value: 'asia' },
] as const;

export { GAMES, PLAYERS, REGIONS, WHERE, WHO };
