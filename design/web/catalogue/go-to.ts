// Where the buttons of a shown screen lead: to another screen, which the viewer around it opens.
import { openPage } from '@scfa-design/preview/tell-viewer';

const ROOM = 'screens/room';
const MENU = 'screens/main-menu';

const joinRoom = (): void => {
  openPage(ROOM, { viewer: 'guest' });
};

const observeRoom = (): void => {
  openPage(ROOM, { viewer: 'observer' });
};

const openSkirmish = (): void => {
  openPage(ROOM, { viewer: 'alone' });
};

/** The look of a faction is a choice of the viewer, so that its own buttons show the same one. */
const dressMenu = (faction: string): void => {
  openPage(MENU, { faction });
};

const hostRoom = (): void => {
  openPage(ROOM, { viewer: 'host' });
};

/** The room stays open behind the menu, whose bar leads back to it. */
const goToMenu = (): void => {
  openPage(MENU, { behind: 'room' });
};

const backToRoom = (): void => {
  openPage(ROOM);
};

export { backToRoom, dressMenu, goToMenu, hostRoom, joinRoom, observeRoom, openSkirmish };
