// The whole main menu: its first page, and what is opened from it.
import { Fragment, h } from 'preact';
import type { JSX } from 'preact';
import type { Opening } from '#catalogue/opened.ts';
import { MenuPage } from '#parts/screens/scenes/menu-page/menu-page.tsx';
import { CornerWindows } from './corners/corner-windows.tsx';
import { DemoBar } from './demo-bar.tsx';
import { DemoBattle } from './demo-battle.tsx';
import { DemoConsole } from './demo-console.tsx';
import { DemoFoot } from './demo-foot.tsx';
import { openedOf } from './demo-opened.tsx';
import { GamesWindows } from './games/games-windows.tsx';
import { useMenu } from './use-menu.ts';

interface Look extends Opening {
  readonly bar: 'broad' | 'folded' | 'least' | 'middle' | 'narrow' | 'wide';
  readonly battle: 'alone' | 'mirrored';
  readonly faction: 'aeon' | 'cybran' | 'seraphim' | 'uef';
  readonly form: 'flat' | 'narrow' | 'wide';
  /** A room stands open behind the menu. */
  readonly inRoom?: boolean;
  /** How much room a line of a game has. */
  readonly room: 'narrow' | 'wide';
}

const DemoMenu = ({ bar, battle, faction, form, inRoom = false, room, ...opening }: Look): JSX.Element => {
  const { corners, games, opened, windows } = useMenu(opening);
  const { close } = windows;
  const { choose, goHome, isWatching, open, openSection, watch } = opened;
  const page = h(MenuPage, {
    bar: (
      <DemoBar
        corners={corners}
        faction={faction}
        inRoom={inRoom}
        onHome={goHome}
        onPage={choose}
        onSection={openSection}
        open={open}
        width={bar}
      />
    ),
    behind: <DemoBattle sides={battle} />,
    foot: <DemoFoot corners={corners} faction={faction} onWatch={watch} watching={open === undefined} />,
    form,
    onReturn: goHome,
    watching: isWatching,
    ...(open === undefined
      ? { main: <DemoConsole faction={faction} form={form} name={corners.name} onChoose={choose} /> }
      : openedOf(open, { form, games, onPage: choose, open: windows.open, room })),
  });
  return (
    <Fragment>
      {page}
      <GamesWindows form={form} game={windows.game} games={games} onClose={close} shows={windows.shows} />
      <CornerWindows corners={corners} faction={faction} form={form} inRoom={inRoom} onPage={choose} />
    </Fragment>
  );
};

export { DemoMenu };
