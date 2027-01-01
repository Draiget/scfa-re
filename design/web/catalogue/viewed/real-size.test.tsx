// A screen in its real size, measured on the page: the viewer tells his inches, and the picture is as large as the thing.
import { describe, expect, it, vi } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { screens } from '#generated/screens.ts';
import { addressNow, openPreview } from './open-preview.ts';
import type { Window } from './open-preview.ts';
import { boxOf, drawnAgain } from './picture.ts';
import told from './real-size.json' with { type: 'json' };

const { phone, says, television, tv, typedPhone, windows } = told;
const PHONE = 'screens/room?screen=pixel10';
const TELEVISION = 'screens/room?screen=tv';
/** The panel is open, which has the fields for the inches. */
const REAL = '&scale=real&about=open';
/** A screen that takes less of its window than this is no picture any more. */
const LEAST_PART = 0.25;
const HUNDRED = 100;

const line = page.getByRole('complementary').getByRole('status');
const ownInches = page.getByRole('spinbutton', { name: 'Your screen' });

const expectSize = async ({ across, down }: { readonly across: number; readonly down: number }): Promise<void> => {
  await expect.poll(() => boxOf('.preview-page').width).toBeCloseTo(across, 1);

  expect(boxOf('.preview-page').height).toBeCloseTo(down, 1);
};

/** Nobody has told the inches yet, and no browser of a test has such a screen. */
const sitDown = async (path: string, size: Window): Promise<void> => {
  localStorage.clear();
  vi.stubGlobal('screen', { height: television.height, width: television.width });
  vi.stubGlobal('devicePixelRatio', 1);
  vi.stubGlobal('outerWidth', size.across);
  vi.stubGlobal('innerWidth', size.across);
  await openPreview(path, size);
  await drawnAgain();
};

describe('a screen in its real size', () => {
  it('opens nothing beside it, and keeps the inches that the viewer types', async () => {
    expect.hasAssertions();

    await sitDown(PHONE, windows.wide);
    await userEvent.click(page.getByRole('button', { name: 'Real size' }));

    await expect.poll(addressNow).toBe(`${PHONE}&scale=real`);

    await userEvent.click(page.getByRole('button', { name: 'About' }));

    await userEvent.fill(ownInches, String(television.inches));
    await expectSize(phone);

    await expect.element(line).toHaveTextContent(says.real);
    expect(addressNow()).toBe(`${PHONE}${REAL}`);

    await openPreview(addressNow(), windows.wide);
    await expectSize(phone);

    await expect.element(ownInches).toHaveValue(television.inches);
  });

  it('has the inches that somebody types for the device, until another one is picked', async () => {
    expect.hasAssertions();

    await sitDown(`${PHONE}${REAL}`, windows.wide);
    await userEvent.fill(ownInches, String(television.inches));
    await userEvent.fill(page.getByRole('spinbutton', { name: 'Phone' }), typedPhone.inches);
    await expectSize(typedPhone);

    expect(addressNow()).toBe(`${PHONE}&scale=real&diagonal=${typedPhone.inches}&about=open`);

    await userEvent.click(page.getByRole('button', { name: 'Tablet' }));

    await expect.poll(addressNow).toBe('screens/room?screen=tab-s11&about=open');
  });

  it('says so where there is no room for it, and can be made to fit', async () => {
    expect.hasAssertions();

    await sitDown(`${TELEVISION}${REAL}`, windows.wide);
    await userEvent.fill(ownInches, String(television.inches));

    await expect.element(line).toHaveTextContent(says.cut);

    await expectSize(tv);

    await userEvent.click(page.getByRole('button', { name: 'Show all of it' }));

    await expect.poll(addressNow).toBe(`${TELEVISION}&about=open`);

    expect(boxOf('.preview-page').width).toBeLessThan(windows.wide.across);
  });

  it('moves nothing when it is asked for beside the open panel', async () => {
    expect.hasAssertions();

    await sitDown(`${PHONE}&about=open`, windows.wide);
    const before = boxOf('.preview-room');
    await userEvent.click(page.getByRole('button', { name: 'Real size' }));
    await userEvent.fill(ownInches, String(television.inches));
    await expectSize(phone);

    expect(boxOf('.preview-room')).toStrictEqual(before);
  });
});

describe('a screen as large as it fits', () => {
  it.each(screens.flatMap((screen) => [windows.low, windows.narrow].map((size) => ({ screen, size }))))(
    'is $screen.id whole in a window of $size.across x $size.down',
    async ({ screen, size }) => {
      expect.hasAssertions();

      await sitDown(`screens/room?screen=${screen.id}`, size);
      const [room, device, shown] = [boxOf('.preview-room'), boxOf('.preview-device'), boxOf('.preview-page')];

      await expect
        .element(page.getByRole('status', { name: 'Scale now' }))
        .toHaveTextContent(`${String(Math.round((shown.width / screen.pixels[0]) * HUNDRED))}%`);

      expect(shown.width / shown.height).toBeCloseTo(screen.across / screen.down, 1);
      expect(shown.width).toBeGreaterThan(size.across * LEAST_PART);

      expect([
        device.left >= room.left,
        device.right <= room.right,
        device.top >= room.top,
        device.bottom <= room.bottom,
        shown.width < device.width,
      ]).toStrictEqual([true, true, true, true, true]);
      expect(document.querySelector('iframe')?.clientWidth).toBe(Math.round(screen.across));
    },
  );
});
