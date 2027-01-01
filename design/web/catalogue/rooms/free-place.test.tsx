// A player takes a free place with the mouse, by its panel on the map and by its line in the list, and the one that he leaves is free from then on.
import { describe, expect, it, onTestFinished } from 'vitest';
import { texts } from '#generated/foundations/values.ts';
import { doSteps, letGoOfAll } from '#testing/input-steps.ts';
import { SCREEN_OF } from '#testing/listed-screens.ts';
import { middleOf } from '#testing/middle.ts';
import { ME } from '#catalogue/who.ts';
import { roomOn } from './shown-room.ts';

const PLACES = 8;
const FREE = 7;
const PRESSED = ['press', 'release'] as const;
/** Where the map and the list stand beside each other: a computer, a laptop, a television, a tablet and a phone. */
const BESIDE = ['1600x900, pointer', '1366x768, pointer', '1280x720, pointer', '1204x753, touch', '740x360, touch'];
const CASES = BESIDE.flatMap((name) => (['host', 'guest', 'observer'] as const).map((viewer) => ({ name, viewer })));

const open = async (name: string, viewer: 'guest' | 'host' | 'observer'): Promise<HTMLElement> => {
  const screen = SCREEN_OF.get(name);
  if (screen === undefined) {
    throw new TypeError(`there is no screen ${name}`);
  }
  onTestFinished(letGoOfAll);
  const show = await roomOn(screen);
  return show({ viewer });
};

const marksIn = (room: Element): readonly HTMLElement[] => [
  ...room.querySelectorAll<HTMLElement>('[role="group"] svg button'),
];
const rowsIn = (room: Element): readonly HTMLElement[] => [...room.querySelectorAll<HTMLElement>('ol li, ul li')];

const needed = (found: HTMLElement | undefined, place: number): HTMLElement => {
  if (found === undefined) {
    throw new TypeError(`there is no place ${String(place)}`);
  }
  return found;
};

/** The number of each place in the list that is the player's own. */
const placesOfMe = (room: Element): readonly number[] =>
  rowsIn(room).flatMap(({ textContent }, index) => (textContent.includes(ME) ? [index + 1] : []));

/** The buttons that take an open place: one, while its panel is open. */
const takeButtons = (): readonly HTMLElement[] =>
  [...document.querySelectorAll<HTMLElement>('dialog button')].filter(
    ({ textContent }) => textContent === texts['places/take'],
  );

/** What takes a click in the middle of a mark, where it is not the mark. */
const coveredIn = (room: Element): readonly (string | undefined)[] =>
  marksIn(room).flatMap((mark) => {
    const { x, y } = middleOf(mark);
    const hit = document.elementFromPoint(x, y);
    return mark.contains(hit) ? [] : [`${mark.textContent} under ${hit?.outerHTML ?? 'nothing'}`];
  });

describe('a place of the map', () => {
  it.each(CASES)('is reached by a click in its middle: $viewer on $name', async ({ name, viewer }) => {
    expect.hasAssertions();

    const room = await open(name, viewer);

    expect(marksIn(room)).toHaveLength(PLACES);
    expect(coveredIn(room)).toStrictEqual([]);
  });

  it.each(CASES)('is taken on the map, and the left one in the list: $viewer on $name', async ({ name, viewer }) => {
    expect.hasAssertions();

    const room = await open(name, viewer);
    const before = placesOfMe(room);
    const [free = FREE] = before;
    await doSteps({ by: 'mouse', part: needed(marksIn(room)[FREE - 1], FREE), steps: PRESSED });

    await expect.poll(takeButtons).toHaveLength(1);

    const [take] = takeButtons();
    await doSteps({ by: 'mouse', part: needed(take, FREE), steps: PRESSED });

    await expect.poll(() => placesOfMe(room)).toStrictEqual([FREE]);

    await doSteps({ by: 'mouse', part: needed(rowsIn(room)[free - 1], free), steps: PRESSED });

    await expect.poll(() => placesOfMe(room)).toStrictEqual([free]);
  });
});
