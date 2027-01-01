// The games that were kept, that the preview shows on the page of loading a game.
import type { JSX } from 'preact';
import { h } from 'preact';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import type { KeptGame } from '#parts/widgets/dialogs/load-game/load-game.tsx';
import { MAPS } from './demo-maps.ts';
import type { DemoMap } from './demo-maps.ts';

const pictureOf = ({ picture }: DemoMap): JSX.Element => h(CardPicture, { address: picture });

/** The map of a kept game, by the file of its record, as the drawn example keeps them. */
const mapNamed = (file: string): DemoMap => {
  const map = MAPS.get(file);
  if (map === undefined) {
    throw new TypeError(`there is no map ${file}`);
  }
  return map;
};

const named = (file: string): Pick<KeptGame, 'map' | 'picture'> => {
  const map = mapNamed(file);
  return { map: map.name, picture: pictureOf(map) };
};

/** The kept games, newest first, as the prototype keeps them. */
const SAVES_DEMO: readonly KeptGame[] = [
  {
    ...named('setons-clutch'),
    long: '1:12:05',
    men: '4v4, against AI',
    name: 'Before the big push',
    size: '18 MB',
    when: 'Today, 21:40',
  },
  {
    ...named('setons-clutch'),
    long: '0:57:30',
    men: '4v4, against AI',
    name: 'Saved by itself',
    own: true,
    size: '16 MB',
    when: 'Today, 21:25',
  },
  {
    ...named('alpha-7-quarantine'),
    long: '0:48:11',
    men: '3v3, with friends',
    name: 'Seraphim rush, the third try',
    size: '14 MB',
    when: 'Yesterday, 23:02',
  },
  {
    ...named('adaptive-hilly-plateau'),
    long: '2:30:44',
    men: '8v8, against AI',
    name: 'Old campaign night',
    old: true,
    size: '41 MB',
    when: '3 November',
  },
  {
    ...named('rotun'),
    long: '0:19:58',
    men: '1v1',
    name: 'Duel with Halcyon',
    size: '5 MB',
    when: '28 October',
  },
];

export { SAVES_DEMO };
