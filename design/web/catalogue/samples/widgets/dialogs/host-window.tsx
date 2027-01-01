// The window that opens a room on FAF, on a server of this game, and without a title.
import { MapPicture } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const whereValues = [
  { label: texts['samples/where-faf'], value: 'faf-forever' },
  { label: texts['samples/where-faf-steam'], value: 'faf-over-steam' },
  { label: texts['samples/where-client-server'], value: 'client-server' },
  { label: texts['samples/where-my-pc'], value: 'my-pc' },
  { label: texts['samples/where-room'], value: 'room' },
] as const;

const gameValues = [
  { label: texts['samples/where-faf'], value: 'fa-forever' },
  { label: texts['samples/mod-faf-beta'], value: 'faf-beta' },
  { label: texts['samples/mod-faf-develop'], value: 'faf-develop' },
  { label: texts['samples/mod-nomads'], value: 'nomads' },
] as const;

const whoValues = [
  { label: texts['samples/everyone'], value: 'everyone' },
  { label: texts['samples/friends-only'], value: 'friends-only' },
] as const;

const playersValues = [
  { label: '2', value: '2' },
  { label: '4', value: '4' },
  { label: '8', value: '8' },
  { label: '16', value: '16' },
] as const;

const regionValues = [
  { label: texts['samples/region-nearest'], value: 'nearest' },
  { label: texts['samples/region-europe'], value: 'europe' },
  { label: texts['samples/region-america'], value: 'america' },
  { label: texts['samples/region-asia'], value: 'asia' },
] as const;

/** What the map's own button writes down when pressed: it is the sample's, not the window's. */
const wholeHeard: string[] = [];

const map = h(MapPicture, {
  onChoose: nothing,
  onRetry: nothing,
  onWhole: (): void => {
    wholeHeard.push(texts['actions/whole-map']);
  },
});

const given = {
  code: '',
  gameTitle: texts['samples/game-title'],
  gameValue: 'fa-forever',
  gameValues,
  map,
  mapKm: 10,
  mapName: texts['samples/map'],
  mapPlaces: 8,
  onClose: nothing,
  onEnforce: nothing,
  onGame: nothing,
  onMap: nothing,
  onPlayers: nothing,
  onRegion: nothing,
  onSubmit: nothing,
  onWhere: nothing,
  onWho: nothing,
  password: '',
  playersValue: '8',
  playersValues,
  ratingFrom: '',
  ratingTo: '',
  regionValue: 'nearest',
  regionValues,
  whereNote: texts['samples/where-faf-note'],
  whereValue: 'faf-forever',
  whereValues,
  whoValue: 'everyone',
  whoValues,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'On a phone': { given: { room: 'narrow' } },
    'On a server of this game': {
      given: { faf: false, whereNote: texts['samples/where-client-server-note'], whereValue: 'client-server' },
    },
    'Without a title': { given: { gameTitle: '' } },
  },
  supplied: [{ heard: wholeHeard, name: texts['actions/whole-map'], role: 'button' }],
};

export { sample };
