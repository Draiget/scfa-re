// A screen has all the room of the window, and what is said about it is a panel that somebody opens.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { screens } from '#generated/screens.ts';
import { addressNow, openPreview } from './open-preview.ts';
import type { Window } from './open-preview.ts';
import told from './stage.json' with { type: 'json' };
import { sitBefore } from './viewer.ts';

const { MONITOR, rooms, wide } = told;
const ROOM = 'screens/room';
const FIRST = 'PC';
const HUNDRED = 100;
const THIS = 'This screen, 24 inches';

const boxOf = (selector: string): DOMRect => document.querySelector(selector)?.getBoundingClientRect() ?? new DOMRect();
const edgesOf = ({ bottom, left, right, top }: Readonly<DOMRect>): readonly number[] =>
  [top, right, bottom, left].map((edge) => Math.round(edge));
/** The units of the page in the frame, from side to side and from top to bottom. */
const unitsOf = (): readonly number[] =>
  [...document.querySelectorAll('iframe')].flatMap(({ clientHeight, clientWidth }) => [clientWidth, clientHeight]);

const usualOf = (device: string): string | undefined =>
  screens.find((screen) => screen.device === device && screen.usual)?.id;

/** The room below the bar is as large as asked for; told is where the bar ends. */
const openRoom = async ({ across, down }: Window): Promise<number> => {
  await openPreview(ROOM, { across, down });
  const { bottom } = boxOf('.preview-bar');
  await page.viewport(across, down + Math.ceil(bottom));

  // The bar need not end on a whole pixel, and a window has only whole ones.
  await expect.poll(() => Math.floor(boxOf('.preview-room').height)).toBe(down);

  return bottom;
};

const panel = page.getByRole('complementary', { name: 'About Room' });
const about = page.getByRole('button', { name: 'About' });
const head = page.getByRole('heading', { level: 1 });

describe('a screen that fills the window', () => {
  it.each(rooms)(
    'reaches every edge in $across x $down, as a $device with $units units',
    async ({ across, device, down, size, units }) => {
      expect.hasAssertions();

      sitBefore({ size });
      const bottom = await openRoom({ across, down });

      await expect.poll(unitsOf).toStrictEqual(units);

      expect(edgesOf(boxOf('.preview-page')).map((edge) => Math.round(edge))).toStrictEqual(
        [bottom, across, down + Math.ceil(bottom), 0].map((edge) => Math.round(edge)),
      );

      const { width } = boxOf('.preview-page');
      const [drawn = 0] = unitsOf();
      const percent = Math.round((width * HUNDRED) / drawn);

      await expect.element(page.getByRole('status', { name: 'Scale now' })).toHaveTextContent(`${String(percent)}%`);

      expect(document.querySelector<HTMLElement>('.preview-room')?.dataset['screen']).toBe(usualOf(device));
    },
  );

  it.each(screens.filter(({ device }) => device === FIRST))(
    'has the units of $id in a room with as many pixels',
    async ({ across, diagonal, down, pixels }) => {
      expect.hasAssertions();

      const [width, height] = pixels;
      sitBefore({ inches: diagonal, size: pixels });
      await openRoom({ across: width, down: height });

      // The room is a part of a pixel higher where the bar ends between two.
      const more = boxOf('.preview-room').height / height;

      await expect.poll(unitsOf).toStrictEqual([Math.round(across), Math.round(down * more)]);

      const said = `${String(Math.round((width * HUNDRED) / across))}%`;

      await expect.element(page.getByRole('status', { name: 'Scale now' })).toHaveTextContent(said);
    },
  );

  it('is the first size of every device, and that of a PC', async () => {
    expect.hasAssertions();

    sitBefore(MONITOR);
    await openPreview(ROOM, wide);
    const sizes = page.getByRole('combobox', { name: 'size' });

    await expect.element(page.getByRole('button', { name: 'PC' })).toHaveAttribute('aria-pressed', 'true');

    await userEvent.click(page.getByRole('button', { name: 'TV' }));

    await expect.poll(addressNow).toBe(`${ROOM}?screen=tv`);

    expect(sizes.element().querySelector('option')?.textContent).toBe(THIS);

    await userEvent.selectOptions(sizes, THIS);

    await expect.poll(addressNow).toBe(ROOM);

    expect(Math.round(boxOf('.preview-page').width)).toBe(wide.across);
  });
});

describe('the panel about a screen', () => {
  it('is closed at first, and turned by its key', async () => {
    expect.hasAssertions();

    await openPreview(ROOM, wide);

    await expect.element(panel).not.toBeInTheDocument();

    await userEvent.keyboard('i');

    await expect.element(panel).toBeVisible();

    expect(boxOf('.preview-page').right).toBe(boxOf('.preview-about').left);
    expect(addressNow()).toBe(`${ROOM}?about=open`);

    await userEvent.keyboard('{Escape}');

    await expect.element(panel).not.toBeInTheDocument();
  });

  it('leads to the page before, and back again', async () => {
    expect.hasAssertions();

    await openPreview(`${ROOM}?about=open`, wide);
    await userEvent.click(panel.getByRole('link', { name: 'Previous: Matchmaking' }));

    await expect.element(head).toHaveTextContent('Matchmaking');
    await expect.element(head).toHaveFocus();

    history.back();

    await expect.element(head).toHaveTextContent('Room');
    await expect.element(head).toHaveFocus();
  });

  it('gives the keyboard back to its button', async () => {
    expect.hasAssertions();

    await openPreview(ROOM, wide);
    await userEvent.click(about);
    await userEvent.click(panel.getByRole('radio', { name: /^Guest/u }));

    await expect.poll(addressNow).toBe(`${ROOM}?about=open&viewer=guest`);

    await userEvent.keyboard('{Escape}');

    await expect.element(panel).not.toBeInTheDocument();
    await expect.element(about).toHaveFocus();
  });
});

describe('a pinch on a screen', () => {
  it.each([
    { ctrlKey: true, kept: true },
    { ctrlKey: false, kept: false },
  ])('never zooms the tool: with Ctrl $ctrlKey', async ({ ctrlKey, kept }) => {
    expect.hasAssertions();

    await openPreview(ROOM, wide);
    const turned = new WheelEvent('wheel', { bubbles: true, cancelable: true, ctrlKey });
    document.querySelector('.preview-room')?.dispatchEvent(turned);

    expect(turned.defaultPrevented).toBe(kept);
  });
});
