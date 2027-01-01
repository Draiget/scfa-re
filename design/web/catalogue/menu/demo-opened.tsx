// What is opened from the menu of the preview. The open games and the saved ones are drawn; each other page shows its name
// In the same place.
import type { ComponentProps } from 'preact';
import type { MenuPage } from '#parts/screens/scenes/menu-page/menu-page.tsx';
import { GameKnown } from './games/game-known.tsx';
import { GamesList } from './games/games-list.tsx';
import type { Shown } from './games/games-windows.tsx';
import type { Games } from './games/use-games.ts';
import { PageStrip } from './pages/page-strip.tsx';
import { SavedGames } from './pages/saved-games.tsx';
import { UndrawnPage } from './pages/undrawn-page.tsx';

type Opened = Pick<ComponentProps<typeof MenuPage>, 'aside' | 'main' | 'shows'>;

interface Around {
  readonly form: 'flat' | 'narrow' | 'wide';
  readonly games: Games;
  /** Opens a page of the menu. */
  readonly onPage: (page: string) => void;
  /** Opens a window over the list. */
  readonly open: Readonly<Record<Shown, () => void>>;
  /** How much room a line of a game has. */
  readonly room: 'narrow' | 'wide';
}

const openedOf = (page: string, { form, games, onPage, open, room }: Around): Opened => {
  if (page !== 'games') {
    const shown = page === 'saves' ? <SavedGames /> : <UndrawnPage page={page} />;
    return {
      main: (
        <PageStrip form={form} onPage={onPage} page={page}>
          {shown}
        </PageStrip>
      ),
      shows: 'panel',
    };
  }
  const { chosen } = games;
  const list = (
    <GamesList
      games={games}
      onFilters={open.filters}
      onHost={open.host}
      onJoin={open.join}
      onSort={open.sort}
      room={room}
    />
  );
  return {
    main: (
      <PageStrip form={form} onPage={onPage} page={page}>
        {list}
      </PageStrip>
    ),
    shows: 'list',
    ...(chosen && {
      aside: (
        <GameKnown
          game={chosen}
          onJoin={open.join}
          onObserve={open.observe}
          room={form === 'wide' ? 'whole' : 'small'}
        />
      ),
    }),
  };
};

export { openedOf };
