// The picture on its canvas is moved and made larger by hand: with the mouse, two fingers, the wheel, and over its own page,
// Which tells what it has heard.
import { act } from 'preact/test-utils';
import { describe, expect, it } from 'vitest';
import { cdp } from 'vitest/browser';
import told from './canvas.json' with { type: 'json' };
import { inWindow } from '#testing/input-steps.ts';
import { boxOf, drawnAgain, openWith, pictureNow, pointAt, scaleNow } from './picture.ts';

const { apart, hand, point, turned, windows } = told;
const AT_100 = 'screens/room?screen=uhd&scale=100';
const FILLED = 'screens/room';

const room = (): Element => document.querySelector('.preview-room') ?? document.body;

const pageSays = async (data: unknown, source = document.querySelector('iframe')?.contentWindow): Promise<void> => {
  await act(() => {
    dispatchEvent(new MessageEvent('message', { data, source: source ?? globalThis.window }));
  });
};

const wheel = async (options: { readonly ctrlKey?: boolean; readonly metaKey?: boolean }): Promise<boolean> => {
  const event = new WheelEvent('wheel', {
    bubbles: true,
    cancelable: true,
    clientX: point.across,
    clientY: point.down,
    deltaY: -turned,
    ...options,
  });
  await act(() => {
    room().dispatchEvent(event);
  });
  return event.defaultPrevented;
};

const touch = async (type: string, distances: readonly number[]): Promise<void> => {
  const touches = distances.map((distance, identifier) => {
    const clientX = point.across + distance;
    return new Touch({
      clientX,
      clientY: point.down,
      identifier,
      screenX: clientX,
      screenY: point.down,
      target: room(),
    });
  });
  await act(() => {
    room().dispatchEvent(new TouchEvent(type, { bubbles: true, cancelable: true, touches }));
  });
};

const expectHeld = (before: readonly number[]): void => {
  const [across = 0, down = 0] = pointAt(point);
  const [wasAcross = 0, wasDown = 0] = before;

  expect(across).toBeCloseTo(wasAcross);
  expect(down).toBeCloseTo(wasDown);
};

describe('the scale by hand', () => {
  it.each([{ ctrlKey: true }, { metaKey: true }])('follows the wheel with %j around the pointer', async (key) => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const [before, { width }] = [pointAt(point), pictureNow()];
    const isKept = await wheel(key);

    expect([isKept, pictureNow().width > width]).toStrictEqual([true, true]);

    expectHeld(before);
  });

  it('stays with the wheel alone', async () => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const before = pictureNow();
    await wheel({});

    expect(pictureNow()).toStrictEqual(before);
  });

  it('follows two fingers around the point between them', async () => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const [before, { width }] = [pointAt(point), pictureNow()];
    const [close = 1, wide = 1] = apart;
    await touch('touchstart', [-close, close]);
    await touch('touchmove', [-wide, wide]);
    await touch('touchend', []);

    expect(pictureNow().width / width).toBeCloseTo(wide / close, 1);

    expectHeld(before);
  });

  it('follows what the page in the frame tells, and no other page', async () => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const before = pictureNow();
    await pageSays({ turn: told.told }, globalThis.window);

    expect(pictureNow()).toStrictEqual(before);

    await pageSays({ turn: told.told });

    expect(pictureNow().width).toBeCloseTo(before.width * told.told.by, 1);
  });

  it('is not there where the screen fills the window', async () => {
    expect.hasAssertions();

    await openWith(FILLED, windows.usual);
    const [before, said] = [pictureNow(), scaleNow.element().textContent];
    const isKept = await wheel({ ctrlKey: true });
    await pageSays({ turn: told.told });

    expect([isKept, pictureNow(), scaleNow.element().textContent]).toStrictEqual([true, before, said]);
  });
});

const press = async (type: 'mouseMoved' | 'mousePressed' | 'mouseReleased', x: number, y: number): Promise<void> => {
  const buttons = type === 'mouseReleased' ? 0 : 1;
  await cdp().send('Input.dispatchMouseEvent', { button: 'left', buttons, clickCount: 1, type, ...inWindow({ x, y }) });
};

/** By the mouse of the browser, which knows which page lies under it. */
const drag = async (): Promise<void> => {
  const { across, down } = point;
  await press('mousePressed', across, down);
  await press('mouseMoved', across + hand.across, down + hand.down);
  await press('mouseReleased', across + hand.across, down + hand.down);
};

/** Counts how often the page in the frame gets another size. */
const layoutsOf = (): { readonly count: () => number } => {
  let count = 0;
  new ResizeObserver(() => {
    count += 1;
  }).observe(document.querySelector('.preview-page') ?? document.body);
  return { count: () => count };
};

describe('a picture larger than its canvas', () => {
  it('is moved by its page only while the space bar is held', async () => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const before = pictureNow();
    await drag();

    expect(pictureNow()).toStrictEqual(before);

    await pageSays({ isHeld: true });
    await drag();
    const after = pictureNow();

    expect([after.left - before.left, after.top - before.top]).toStrictEqual([hand.across, hand.down]);

    await pageSays({ isHeld: false });
    await drag();

    expect(pictureNow()).toStrictEqual(after);
  });

  it('is never moved beyond its edge', async () => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const far = { across: told.far, down: told.far };
    await pageSays({ turn: { ...told.told, by: 1, moved: far } });
    const [device, canvas] = [boxOf('.preview-device'), boxOf('.preview-room')];

    expect([device.left >= canvas.left, device.top >= canvas.top]).toStrictEqual([true, true]);
    expect(pictureNow().left).toBeLessThan(point.across);
  });

  it('is laid out once, however it is moved', async () => {
    expect.hasAssertions();

    await openWith(AT_100, windows.usual);
    const frame = document.querySelector('iframe');
    const layouts = layoutsOf();

    await expect.poll(layouts.count).toBe(1);

    await wheel({ ctrlKey: true });
    await pageSays({ turn: { ...told.told, by: 1, moved: hand } });
    await drawnAgain();

    expect(layouts.count()).toBe(1);
    expect(document.querySelector('iframe')).toBe(frame);
  });
});
