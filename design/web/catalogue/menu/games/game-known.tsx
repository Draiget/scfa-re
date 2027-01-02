// What is known of the chosen game: its map, its players by their teams, its facts, and what joining it means.
import { h } from 'preact';
import type { JSX } from 'preact';
import { GameDetail } from '#parts/widgets/details/game-detail/game-detail.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import { askedOf, evenOf, isFit, isFull, mapOfGame } from './known-of-game.ts';
import type { OpenGame } from './open-games.ts';
import { TeamsOfGame } from './teams-of-game.tsx';

interface Around {
  readonly game: OpenGame;
  readonly onJoin: () => void;
  readonly onObserve: () => void;
  /** How much room it has. */
  readonly room: 'small' | 'whole';
}

const OUTSIDE = 'Your rating is outside what the host asks. He can still refuse you.';
const GETS = 'Join first gets what is missing on this computer.';

/** Why no place can be taken, or what joining asks for first. */
const noteOf = (game: OpenGame): string | undefined => {
  if (isFull(game)) {
    return texts['menu-games/full-title'];
  }
  if (game.password !== undefined) {
    return texts['games/private-note'];
  }
  if (game.mapMissing) {
    return GETS;
  }
  return isFit(game) ? undefined : OUTSIDE;
};

const joinOf = (game: OpenGame): string => {
  if (isFull(game)) {
    return texts['games/full'];
  }
  return game.password === undefined ? texts['games/join'] : texts['games/enter-password'];
};

const GameKnown = ({ game, onJoin, onObserve, room }: Around): JSX.Element => {
  const map = mapOfGame(game);
  const size = filled(texts['menu-games/map-size'], { km: map.size, places: map.places.length });
  const known = {
    age: `${String(game.age)} min`,
    even: evenOf(game),
    full: isFull(game),
    host: game.host,
    join: joinOf(game),
    mapInfo: game.mapMissing ? `${size}. ${texts['games/where-on-pc']}` : size,
    mapName: map.name,
    mod: game.mod ?? texts['games/fa-forever'],
    mods: game.mods.length === 0 ? texts['games/none'] : game.mods.join(', '),
    note: noteOf(game),
    observers: game.observers,
    onJoin,
    onObserve,
    picture: <CardPicture address={map.smallPicture} />,
    rating: askedOf(game, texts['games/any-rating']),
    room,
    title: game.title,
  };
  return h(GameDetail, { ...known, children: room === 'whole' && <TeamsOfGame game={game} /> });
};

export { GameKnown };
