// The map of the room under fingers: scrolling at the whole map, a pinch anchored where it lands, a tremor that is
// No pinch, a double tap on a place, a picture that did not come, and a room on a map with as many places as it has.
import { describe, expect, it } from 'vitest';
import { cdp, userEvent } from 'vitest/browser';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { DEMO_MAP, mapForPlaces } from './demo-maps.ts';
import {
  ALL_THE_WAY,
  HALF,
  MOST,
  NEARER,
  PIXEL,
  QUARTER,
  TWICE,
  beside,
  desk,
  landAt,
  markOf,
  needed,
  phone,
  picture,
  pointAt,
  show,
  sizeOf,
  square,
  timesNearer,
  turn,
} from './shown-map.ts';

const TWELVE = 12;
const SIXTEEN = 16;
/** The width of the small pictures. */
const SMALL = 640;
const HUNDRED = 100;

const missingText = (): string => square().querySelector('[data-state="missing"]')?.textContent ?? '';

/** Which picture is as large as the square asks for. */
const fittingPicture = (): string =>
  picture().getBoundingClientRect().width * devicePixelRatio > SMALL ? '-2560' : '-640';

const pointsOf = (layer: Element): readonly (readonly number[])[] =>
  [...layer.querySelectorAll('foreignObject[width="1"]')].map((point) => [
    Number(point.getAttribute('x')?.replace('%', '')) / HUNDRED,
    Number(point.getAttribute('y')?.replace('%', '')) / HUNDRED,
  ]);

const press = (type: string, pointerId: number, where: { readonly x: number; readonly y: number }): void => {
  const event = new PointerEvent(type, {
    bubbles: true,
    button: 0,
    buttons: 1,
    clientX: where.x,
    clientY: where.y,
    pointerId,
  });
  needed(document.elementFromPoint(where.x, where.y), 'piece there').dispatchEvent(event);
};

describe.each([desk, phone])('the map under fingers on a screen of %s', (name) => {
  it('lets one finger scroll the page at the whole map, and takes the hand when magnified', async () => {
    expect.hasAssertions();

    await show(name);

    expect(getComputedStyle(square()).touchAction).toBe('pan-x pan-y');

    turn(pointAt(QUARTER.left, QUARTER.down), { deltaY: NEARER });

    await expect.poll(timesNearer).toBeGreaterThan(1 + HALF);

    expect(getComputedStyle(square()).touchAction).toBe('none');
  });

  it('takes the small picture where the square is small, and the large one when it is magnified', async () => {
    expect.hasAssertions();

    await show(name);

    await expect.poll(() => picture().getAttribute('src')).toContain(fittingPicture());

    turn(pointAt(QUARTER.left, QUARTER.down), { deltaY: ALL_THE_WAY });

    await expect.poll(() => picture().getAttribute('src')).toContain('-2560');
  });

  it('chooses a place once on a double click on its mark, and never magnifies', async () => {
    expect.hasAssertions();

    await show(name);
    const clicks: number[] = [];
    markOf(1).addEventListener('click', () => {
      clicks.push(1);
    });

    await userEvent.dblClick(markOf(1));

    await expect.poll(() => clicks.length).toBe(1);

    expect(timesNearer()).toBe(1);
  });

  it('shows the missing ground with the name of the map where its picture did not come, and tries again', async () => {
    expect.hasAssertions();

    await show(name);
    picture().dispatchEvent(new Event('error'));

    await expect.poll(missingText).toContain(DEMO_MAP.name);

    const buttons = [...square().querySelectorAll('button')];
    const retry = needed(
      buttons.find(({ textContent }) => textContent === texts['actions/try-again']),
      'way to ask for the picture again',
    );
    retry.click();

    await expect.poll(() => square().querySelector('[data-state="missing"]')).toBeNull();
  });
});

/** Two fingers move apart at a point of the window, as the browser itself takes them from a screen. */
const pinchAt = async ({ x, y }: { readonly x: number; readonly y: number }): Promise<void> => {
  const { left, top } = needed(frameElement, 'frame of the test').getBoundingClientRect();
  await cdp().send('Input.synthesizePinchGesture', {
    gestureSourceType: 'touch',
    relativeSpeed: 1600,
    scaleFactor: TWICE,
    x: left + x,
    y: top + y,
  });
};

const pageZoom = (): number => needed(parent.visualViewport, 'view of the page').scale;

describe('a double click and a drag on the map', () => {
  it('mark no words of it', async () => {
    expect.hasAssertions();

    await show(desk);
    const start = new Event('selectstart', { bubbles: true, cancelable: true });
    markOf(1).dispatchEvent(start);
    await userEvent.dblClick(markOf(1));

    expect([start.defaultPrevented, String(getSelection())]).toStrictEqual([true, '']);
  });
});

describe('two fingers on a screen of touch', () => {
  it('magnify the map at the point between them and not the page, and the marks keep their size', async () => {
    expect.hasAssertions();

    await show(phone);
    const at = pointAt(QUARTER.left, QUARTER.down);
    const [before, land] = [beside(), landAt(at)];
    const mark = sizeOf(markOf(1));
    await pinchAt(at);

    await expect.poll(timesNearer).toBeGreaterThan(1 + HALF);

    expect(pageZoom()).toBe(1);
    expect([landAt(at), beside(), sizeOf(markOf(1))]).toStrictEqual([
      land.map((share) => expect.closeTo(share) as unknown),
      before,
      mark,
    ]);
  });

  it('does not take a tremor of its second finger for a pinch', async () => {
    expect.hasAssertions();

    await show(phone);
    const at = pointAt(HALF, HALF);
    const second = { x: at.x + square().clientWidth / MOST, y: at.y };
    press('pointerdown', 1, at);
    press('pointerdown', 2, second);
    press('pointermove', 2, { x: second.x + PIXEL, y: second.y });
    press('pointerup', 2, second);
    press('pointerup', 1, at);
    const chosen: number[] = [];
    markOf(1).addEventListener('click', () => {
      chosen.push(1);
    });
    markOf(1).dispatchEvent(new MouseEvent('click', { bubbles: true, cancelable: true }));

    expect(chosen).toStrictEqual([1]);
    expect(timesNearer()).toBe(1);
  });
});

describe.each([TWELVE, SIXTEEN])('a room of %i places', (places) => {
  it('stands on a map with that many places, at their real points', async () => {
    expect.hasAssertions();

    await show(phone, 'reduced', places);
    const map = mapForPlaces(places);

    expect(square().getAttribute('aria-label')).toBe(map.name);

    // The low bar of a phone shows the size alone: the places are seen on the map, and the button says them.
    const side = `${String(map.size)} x ${String(map.size)} km`;

    expect(document.querySelector('main')?.textContent).toContain(side);
    expect(document.querySelector(`main button[aria-label^="${map.name}, "]`)?.ariaLabel).toBe(
      `${map.name}, ${side}, ${String(places)} places`,
    );

    expect([...square().querySelectorAll('svg button')]).toHaveLength(places);

    const marksLayer = needed(square().querySelector('svg:has(button)'), 'marks of the places');

    expect(pointsOf(marksLayer)).toStrictEqual(
      map.places.map((spot) => [expect.closeTo(spot.x) as unknown, expect.closeTo(spot.y) as unknown]),
    );
  });
});
