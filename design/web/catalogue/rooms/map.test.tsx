// The map of the room comes nearer inside its square, and neither the page nor anything beside the map moves with it.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import {
  ALL_THE_WAY,
  HALF,
  MOST,
  NEARER,
  PINCHED,
  PIXEL,
  QUARTER,
  TWICE,
  beside,
  desk,
  landAt,
  markOf,
  needed,
  phone,
  pointAt,
  show,
  sizeOf,
  square,
  timesNearer,
  turn,
  whole,
} from './shown-map.ts';

describe.each([desk, phone])('the map on a screen of %s', (name) => {
  it.each([
    ['a wheel', { deltaY: NEARER }],
    ['two fingers on a trackpad', { ctrlKey: true, deltaY: PINCHED }],
  ])('comes nearer at the point under the pointer, by %s', async (_by, turned) => {
    expect.hasAssertions();

    await show(name);
    const at = pointAt(QUARTER.left, QUARTER.down);
    const [before, land] = [beside(), landAt(at)];
    const mark = sizeOf(markOf(1));
    const wheel = turn(at, turned);

    await expect.poll(timesNearer).toBeGreaterThan(1 + HALF);

    expect(wheel).toHaveProperty('defaultPrevented', true);
    expect([landAt(at), beside(), sizeOf(markOf(1))]).toStrictEqual([
      land.map((share) => expect.closeTo(share) as unknown),
      before,
      mark,
    ]);
  });

  it('comes no nearer than eight times, and back to the whole by its button', async () => {
    expect.hasAssertions();

    await show(name);
    const at = pointAt(QUARTER.left, QUARTER.down);
    turn(at, { deltaY: ALL_THE_WAY });

    await expect.poll(timesNearer).toBeCloseTo(MOST);

    whole().click();

    await expect.poll(timesNearer).toBe(1);

    expect(document.activeElement).toBe(square());
    expect(getComputedStyle(whole()).visibility).toBe('hidden');
  });

  it('follows the keys + - 0 and the arrows, never beyond its edge', async () => {
    expect.hasAssertions();

    await show(name);
    square().focus();
    await userEvent.keyboard('{ArrowLeft}');

    expect(timesNearer()).toBe(1);

    await userEvent.keyboard('+');

    await expect.poll(timesNearer).toBeCloseTo(1 + HALF);

    await userEvent.keyboard('{ArrowLeft}{ArrowLeft}{ArrowLeft}{ArrowUp}{ArrowUp}{ArrowUp}');

    await expect
      .poll(() => landAt(pointAt(0, 0)).map((share) => Math.round(share * square().clientWidth)))
      .toStrictEqual([0, 0]);

    await userEvent.keyboard('0');

    await expect.poll(timesNearer).toBe(1);
  });

  it('comes nearer where it is clicked twice, and is dragged without a click on a place', async () => {
    expect.hasAssertions();

    await show(name);
    const at = pointAt(HALF, HALF);
    await userEvent.dblClick(square());

    await expect.poll(timesNearer).toBe(TWICE);

    const land = landAt(at);
    const step = { button: 0, buttons: 1, pointerId: 1 };
    const to = { x: at.x + square().clientWidth / MOST, y: at.y };
    const press = (type: string, where: { readonly x: number; readonly y: number }): void => {
      const event = new PointerEvent(type, { ...step, bubbles: true, clientX: where.x, clientY: where.y });
      needed(document.elementFromPoint(at.x, at.y), 'piece there').dispatchEvent(event);
    };
    press('pointerdown', at);
    press('pointermove', to);
    press('pointerup', to);
    const click = new MouseEvent('click', { bubbles: true, cancelable: true });
    const chosen: number[] = [];
    markOf(1).addEventListener('click', () => {
      chosen.push(1);
    });
    markOf(1).dispatchEvent(click);

    await expect.poll(() => landAt(to)[0]).toBeCloseTo(needed(land[0], 'land'));

    expect(chosen).toStrictEqual([]);
  });
});

describe('a glide', () => {
  it('goes through what lies between, without a step back', async () => {
    expect.hasAssertions();

    await show(desk, 'full');
    turn(pointAt(HALF, HALF), { deltaY: ALL_THE_WAY });
    const seen: number[] = [];

    await expect
      .poll(() => {
        seen.push(timesNearer());
        return seen.at(-1);
      })
      .toBeCloseTo(MOST);

    expect(seen.findLast((times) => times < MOST - PIXEL)).toBeGreaterThan(1);
    expect(seen).toStrictEqual(seen.toSorted((one, other) => one - other));
  });
});
