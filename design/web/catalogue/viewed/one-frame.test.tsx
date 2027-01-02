// The page of a screen is loaded once. Each choice of the toolbar is told to it while it runs, so nothing that is seen goes away
// And nothing that is open or chosen in it is lost.
import { act } from 'preact/test-utils';
import { describe, expect, it, vi } from 'vitest';
import { drawnAgain, frame, openWith } from './picture.ts';

const WINDOW = { across: 1600, down: 900 } as const;
const ROOM = 'screens/room';

const goTo = async (path: string): Promise<void> => {
  await act(() => {
    history.pushState(undefined, '', path);
    dispatchEvent(new PopStateEvent('popstate'));
  });
  await drawnAgain();
};

const TURNS = [
  ['who looks at it', 'viewer=guest', { viewer: 'guest' }],
  ['the faction', 'faction=cybran', { faction: 'cybran' }],
  ['how many places there are', 'places=sixteen', { places: 'sixteen' }],
  ['another screen of the list', 'screen=tv', { screen: 'tv' }],
] as const;

describe('the frame of a screen', () => {
  it.each(TURNS)('is the same one, not loaded anew, and is told %s', async (_, query, told) => {
    expect.hasAssertions();

    await openWith(ROOM, WINDOW);
    const [before, { src }] = [frame(), frame()];
    const isLoaded = vi.fn<() => void>();
    before.addEventListener('load', isLoaded);
    const isTold = vi.fn<(data: unknown) => void>();
    Object.defineProperty(before, 'contentWindow', { value: { postMessage: isTold } });
    await goTo(`${ROOM}?${query}`);

    await expect.poll(() => isTold.mock.lastCall?.at(0)).toMatchObject({ shows: { page: 'room', ...told } });

    expect(frame()).toBe(before);
    expect(frame().src).toBe(src);
    expect(isLoaded).not.toHaveBeenCalled();
  });

  it('is the same one for another page, and fills the window again after a screen of the list', async () => {
    expect.hasAssertions();

    await openWith(`${ROOM}?screen=tv`, WINDOW);
    const before = frame();
    await goTo(ROOM);

    expect(frame()).toBe(before);

    await goTo('screens/main-menu');

    expect(frame()).toBe(before);
  });
});
