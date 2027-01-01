// Spawn under the map, or in More on a small screen, opens the list of the ways to begin, in the room and in a skirmish.
// Whichever is chosen, it is shown there whole.
import { act } from 'preact/test-utils';
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { buttonOf, press } from './over/pressed-in-room.ts';
import { roomOn } from './shown-room.ts';
import { OPTIONS } from './windows/rules-data.ts';

const SPAWN = texts['maps/spawn'];
const LAPTOP = { high: 768, input: 'pointer', name: 'laptop', wide: 1366 } as const;
const PHONE = { high: 844, input: 'touch', name: 'phone', wide: 390 } as const;
const VALUES = OPTIONS.find(({ key }) => key === 'TeamSpawn')?.values ?? [];

const LIST = `[role="menu"][aria-label="${SPAWN}"]`;

const choicesIn = (room: Element): readonly HTMLElement[] => [
  ...room.querySelectorAll<HTMLElement>(`${LIST} [role="menuitemradio"]`),
];

/** Presses the choice with this index by the mouse. */
const choose = async (room: Element, index: number): Promise<void> => {
  await userEvent.click(choicesIn(room)[index] ?? room);
};

/** The page over the room. */
const pageIn = (room: Element): Element => room.querySelector('section[data-closes]') ?? room;

/** What is written in an element and is not shown whole. */
const cutIn = (element: HTMLElement): readonly string[] =>
  [element, ...element.querySelectorAll<HTMLElement>('*')]
    .filter((one) => one.textContent !== '' && one.scrollWidth > one.clientWidth && one.clientWidth > 0)
    .map(({ textContent }) => textContent);

/** The button under the map, or the line of More that stands for it on a screen without room for the button. */
const wayIn = async (room: Element): Promise<HTMLElement> => {
  const ofName = (kind: string): HTMLElement | undefined =>
    [...room.querySelectorAll<HTMLElement>(kind)].find(({ textContent }) => textContent.startsWith(SPAWN));
  const own = ofName('button');
  if (own !== undefined) {
    return own;
  }
  await act(() => {
    buttonOf(room, texts['actions/more']).click();
  });
  return ofName('[role="menuitemradio"]') ?? buttonOf(room, SPAWN);
};

const ROOMS = [
  ['the room', LAPTOP, 'host'],
  ['a skirmish', LAPTOP, 'alone'],
  ['the room on a phone', PHONE, 'host'],
] as const;

describe('where the players begin', () => {
  it.each(ROOMS)('opens its list by a press in %s, and the chosen one is in force', async (_, screen, viewer) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    const room = show({ viewer });
    await press(room, SPAWN);

    await expect.poll(() => choicesIn(room).map(({ textContent }) => textContent)).toStrictEqual(VALUES);

    await choose(room, VALUES.length - 1);

    await expect.poll(() => choicesIn(room)).toHaveLength(0);

    expect(buttonOf(room, SPAWN).textContent).toContain(texts['spawns/flexible-revealed']);

    await press(room, SPAWN);

    await expect.poll(() => room.querySelector(`${LIST} [aria-checked="true"]`)?.textContent).toBe(VALUES.at(-1));
  });

  it('sets the game option of the same name', async () => {
    expect.hasAssertions();

    const show = await roomOn(LAPTOP);
    const room = show({});
    await press(room, SPAWN);
    await choose(room, 1);
    await press(room, texts['rules/game-options']);
    const page = pageIn(room);
    await press(page, 'Teams');

    await expect.poll(() => buttonOf(page, SPAWN).textContent).toContain(VALUES[1]);
  });

  it.each(SCREENS)('shows every way whole where it is opened and in its list: $name, $wide x $high', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);
    const room = show({ opens: 'spawn.map' });
    const cut = await Array.fromAsync(VALUES.keys(), async (index) => {
      await act(() => {
        choicesIn(room)[index]?.click();
      });
      const way = await wayIn(room);
      const onWay = cutIn(way);
      await act(() => {
        way.click();
      });
      return [...onWay, ...choicesIn(room).flatMap((choice) => cutIn(choice))];
    });

    expect(choicesIn(room)).toHaveLength(VALUES.length);
    expect(cut.flat()).toStrictEqual([]);
  });
});
