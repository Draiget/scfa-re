// Where the panel of a place of the map stands: beside the place that was pressed, its most used part as high as the place, its
// Title the furthest; and whole on the screen wherever the place is. In the list a panel stands at the pointer.
import { describe, expect, it, onTestFinished } from 'vitest';
import { doSteps, letGoOfAll } from '#testing/input-steps.ts';
import { SCREEN_OF } from '#testing/listed-screens.ts';
import { middleOf } from '#testing/middle.ts';
import { roomOn } from './shown-room.ts';

const PRESSED = ['press', 'release'] as const;
const SCREENS = ['1600x900, pointer', '1366x768, pointer', '1280x720, pointer'];
const PLACES = Array.from({ length: 8 }, (_none, index) => index + 1);
const CASES = SCREENS.flatMap((name) => PLACES.map((place) => ({ name, place })));
/** So low that the lowest place has no room for its panel below it. */
const LOW = { high: 640, input: 'pointer', name: '1280x640, pointer', wide: 1280 } as const;
/** What is left between the place and its panel. */
const GAP = 10;
/** A rounded pixel on each side. */
const ROUNDED = 1.5;
const RIM = 12;
/** The pointer stands over the panel, not beyond it. */
const LESS = 20;

const needed = <One,>(found: One | null | undefined, what: string): One => {
  if (found === undefined || found === null) {
    throw new TypeError(`there is no ${what}`);
  }
  return found;
};

const roomNamed = async (name: string): Promise<HTMLElement> => {
  onTestFinished(letGoOfAll);
  const show = await roomOn(needed(SCREEN_OF.get(name), name));
  return show({ viewer: 'host' });
};

const marksIn = (room: Element): readonly HTMLElement[] => [
  ...room.querySelectorAll<HTMLElement>('button[data-place]'),
];

const nearestIn = (panel: Element): HTMLElement =>
  needed(panel.querySelector<HTMLElement>('[data-nearest] button'), 'nearest part');

const markIn = (room: Element, place: number): HTMLElement =>
  needed(room.querySelector<HTMLElement>(`button[data-place="${String(place)}"]`), `place ${String(place)}`);

const panelOver = async (): Promise<HTMLElement> => {
  await expect.poll(() => document.querySelector('dialog section')).not.toBeNull();

  return needed(document.querySelector<HTMLElement>('dialog section'), 'panel');
};

const pressedPlace = async (name: string, place: number): Promise<Readonly<Record<'mark' | 'panel', HTMLElement>>> => {
  const room = await roomNamed(name);
  const mark = markIn(room, place);
  await doSteps({ by: 'mouse', part: mark, steps: PRESSED });
  return { mark, panel: await panelOver() };
};

/** How far apart two boxes stand across the screen; 0 where they lie over each other. */
const between = (one: Readonly<DOMRect>, other: Readonly<DOMRect>): number =>
  Math.max(one.left - other.right, other.left - one.right, 0);

/** How much higher or lower the middle of one thing stands than the middle of the other. */
const higher = (one: HTMLElement, other: HTMLElement): number => Math.abs(middleOf(one).y - middleOf(other).y);

const lowestIn = (room: Element): HTMLElement =>
  needed(marksIn(room).toSorted((one, other) => middleOf(other).y - middleOf(one).y)[0], 'place');

describe('the panel of a place of the map', () => {
  it.each(CASES)('stands right beside place $place, whole on $name', async ({ name, place }) => {
    expect.hasAssertions();

    const { mark, panel } = await pressedPlace(name, place);
    const box = panel.getBoundingClientRect();

    const apart = between(box, mark.getBoundingClientRect());

    expect(Math.abs(apart - GAP)).toBeLessThanOrEqual(ROUNDED);
    expect(Math.min(box.left, box.top)).toBeGreaterThanOrEqual(RIM - 1);
    expect(box.right).toBeLessThanOrEqual(innerWidth - RIM + 1);
    expect(box.bottom).toBeLessThanOrEqual(innerHeight - RIM + 1);
  });

  it.each(CASES)('has its most used part as high as place $place on $name', async ({ name, place }) => {
    expect.hasAssertions();

    const { mark, panel } = await pressedPlace(name, place);
    const { bottom, top } = panel.getBoundingClientRect();
    // At the very edge of the screen the panel gives way, and only there: this much is left to the nearer edge.
    const left = Math.max(Math.min(top, innerHeight - bottom) - RIM, 0);

    const off = higher(nearestIn(panel), mark);

    expect(Math.min(off, left)).toBeLessThanOrEqual(ROUNDED);
  });

  it('turns its parts round where it opens upwards', async () => {
    expect.hasAssertions();

    const show = await roomOn(LOW);
    const lowest = lowestIn(show({ viewer: 'host' }));
    await doSteps({ by: 'mouse', part: lowest, steps: PRESSED });
    const panel = await panelOver();
    const title = needed(panel.querySelector<HTMLElement>('h2, h3'), 'title');

    await expect.poll(() => middleOf(title).y).toBeLessThan(middleOf(nearestIn(panel)).y);

    expect(higher(nearestIn(panel), lowest)).toBeLessThanOrEqual(ROUNDED);
  });
});

describe('a panel from the list', () => {
  it('stands at the pointer, below what was pressed', async () => {
    expect.hasAssertions();

    const room = await roomNamed('1600x900, pointer');
    const name = needed(
      [...room.querySelectorAll<HTMLElement>('ol button, ul button')].find(({ textContent }) =>
        textContent.includes('M3RT1N99'),
      ),
      'name',
    );
    await doSteps({ by: 'mouse', part: name, steps: PRESSED });
    const panel = await panelOver();
    const box = panel.getBoundingClientRect();
    const { x } = middleOf(name);

    expect(box.left).toBeLessThan(x);
    expect(box.right).toBeGreaterThan(x + LESS);
    expect(Math.abs(box.top - name.getBoundingClientRect().bottom - GAP)).toBeLessThanOrEqual(ROUNDED);
  });
});
