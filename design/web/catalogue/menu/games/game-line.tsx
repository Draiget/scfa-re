// One open game of the preview: a line of the list, or a tile.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { GameCard } from '#parts/components/data-display/game-card/game-card.tsx';
import { GameRow } from '#parts/components/data-display/game-row/game-row.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { CardPicture } from '#catalogue/menu/card-picture.tsx';
import { askedOf, isFit, isFull, mapOfGame, meanOf, written } from './known-of-game.ts';
import type { OpenGame } from './open-games.ts';
import type { View } from './use-games.ts';

interface Around {
  readonly chosen: boolean;
  readonly game: OpenGame;
  /** Called with its title. */
  readonly onChoose: (title: string) => void;
  /** A press on the line leads into the room, as the button does. */
  readonly onJoin: () => void;
  readonly room: NonNullable<ComponentProps<typeof GameRow>['room']>;
  readonly view: View;
}

type Tags = Pick<
  ComponentProps<typeof GameCard>,
  'clientServer' | 'featured' | 'friend' | 'locked' | 'modCount' | 'modName'
>;

const tagsOf = ({ friend, kind, mod, mods, password }: OpenGame): Tags => ({
  clientServer: kind === 'client-server',
  featured: mod,
  friend: friend === true,
  locked: password !== undefined,
  ...(mods.length > 0 && { modCount: mods.length }),
  ...(mods.length === 1 && { modName: mods[0] }),
});

const GameLine = ({ chosen, game, onChoose, onJoin, room, view }: Around): JSX.Element => {
  const { age, host, seated, title } = game;
  const map = mapOfGame(game);
  const look = useCallback((): void => {
    onChoose(title);
  }, [onChoose, title]);
  const given = {
    ...tagsOf(game),
    full: isFull(game),
    host,
    onChoose: useCallback((): void => {
      look();
      onJoin();
    }, [look, onJoin]),
    picture: <CardPicture address={map.smallPicture} />,
    seated: seated.length,
    title,
  };
  // What is known of a game stands beside the list while the hand or the keyboard is on its line.
  return (
    <div onFocusCapture={look} onMouseEnter={look}>
      {view === 'tiles'
        ? h(GameCard, { ...given, lit: chosen, mapName: map.name, places: map.places.length })
        : h(GameRow, {
            ...given,
            age: `${String(age)} min`,
            chosen,
            map: map.name,
            maximum: map.places.length,
            mean: written(meanOf(game)),
            outside: !isFit(game),
            rating: askedOf(game, texts['games/any-rating']),
            room,
          })}
    </div>
  );
};

export { GameLine };
