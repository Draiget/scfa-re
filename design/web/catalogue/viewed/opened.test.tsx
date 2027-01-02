// What is open on a screen stands in the address: Back closes it, Forward opens it again, a reload shows the same, and no choice
// Of the toolbar closes it.
import { act } from 'preact/test-utils';
import { describe, expect, it, vi } from 'vitest';
import { page } from 'vitest/browser';
import { addressNow, openPreview } from './open-preview.ts';
import { drawnAgain, frame, openWith } from './picture.ts';

const WINDOW = { across: 1600, down: 900 } as const;
const ROOM = 'screens/room';
const MENU = 'screens/main-menu';

/** The page of the screen says that this is open on it now. */
const says = async (opened: string, path = ROOM): Promise<void> => {
  await act(() => {
    const data = { opens: { options: { opened }, path } };
    dispatchEvent(new MessageEvent('message', { data, source: frame().contentWindow }));
  });
};

const isAt = async (address: string): Promise<void> => {
  await expect.poll(addressNow).toBe(address);

  await drawnAgain();
};

const SCREENS = [
  [ROOM, 'maps', 'filters'],
  [MENU, 'games', 'host'],
] as const;

describe('what is open on a screen', () => {
  it.each(SCREENS)('of %s is a step of the browser, and so is a window on it', async (path, name, window) => {
    expect.hasAssertions();

    await openWith(path, WINDOW);
    await says(name, path);
    await isAt(`${path}?opened=${name}`);
    await says(`${name}.${window}`, path);
    await isAt(`${path}?opened=${name}.${window}`);
    history.back();
    await isAt(`${path}?opened=${name}`);
    history.back();
    await isAt(path);
    history.forward();
    await isAt(`${path}?opened=${name}`);
    history.forward();
    await isAt(`${path}?opened=${name}.${window}`);
  });

  it('closes by the same way back, so that Forward opens it again', async () => {
    expect.hasAssertions();

    await openWith(ROOM, WINDOW);
    await says('maps');
    await says('maps.filters');
    await says('nothing');
    await isAt(ROOM);
    history.forward();
    await isAt(`${ROOM}?opened=maps`);
  });

  it('closes where a link led right to it, and never leaves the screen', async () => {
    expect.hasAssertions();

    await openWith(`${ROOM}?opened=maps.filters`, WINDOW);
    await says('maps');
    await isAt(`${ROOM}?opened=maps`);
    await says('nothing');
    await isAt(ROOM);
  });

  it('opens one after another has closed, though the browser goes back a moment later', async () => {
    expect.hasAssertions();

    await openWith(ROOM, WINDOW);
    await says('leave');
    await act(async () => {
      await says('nothing');
      await says('nothing', MENU);
    });
    await isAt(MENU);
    history.back();
    await isAt(ROOM);
  });

  it('stays open through the choices of the toolbar, and Back takes none of them away', async () => {
    expect.hasAssertions();

    await openWith(ROOM, WINDOW);
    await says('options');
    await page.getByRole('button', { name: 'Cybran' }).click();
    await isAt(`${ROOM}?faction=cybran&opened=options`);
    await page.getByRole('combobox', { name: 'size' }).selectOptions('laptop');
    await isAt(`${ROOM}?faction=cybran&screen=laptop&opened=options`);
    history.back();
    await isAt(`${ROOM}?faction=cybran&screen=laptop`);
  });

  it('is told to the page of the screen, after a reload too', async () => {
    expect.hasAssertions();

    await openWith(ROOM, WINDOW);
    await says('mods');
    await openPreview(addressNow(), WINDOW);
    const isTold = vi.fn<(data: unknown) => void>();
    Object.defineProperty(frame(), 'contentWindow', { value: { postMessage: isTold } });
    await isAt(`${ROOM}?opened=mods`);

    expect(frame().src).toContain('blank');

    await page.getByRole('button', { name: 'Aeon' }).click();

    await expect
      .poll(() => isTold.mock.lastCall?.at(0))
      .toMatchObject({
        shows: { faction: 'aeon', opened: 'mods', page: 'room' },
      });
  });
});
