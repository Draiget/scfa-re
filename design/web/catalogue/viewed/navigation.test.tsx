// The ways through the preview: the bar with every area stands in view wherever somebody is, and the keyboard is enough.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { addressNow, openPreview } from './open-preview.ts';
import told from './navigation.json' with { type: 'json' };

const { areas, gathering, places, screens, windows } = told;

const bar = page.getByRole('navigation', { name: 'Areas' });
const list = page.getByRole('navigation', { name: 'Pages of this area' });
const search = page.getByRole('searchbox', { name: 'Find a page' });
const listButton = page.getByRole('button', { name: /^(?:Screens|Library)$/u });
const head = page.getByRole('heading', { level: 1 });

/** What the tool may take from the height of a small window. */
const THREE_ROWS = 140;

const boxOf = (selector: string): DOMRect => document.querySelector(selector)?.getBoundingClientRect() ?? new DOMRect();

/** Nothing lies over the middle of a link, and it is in the window. */
const isInReach = (link: Element): boolean => {
  const { height, left, top, width } = link.getBoundingClientRect();
  return link.contains(document.elementFromPoint(left + width / 2, top + height / 2));
};

/** The same after the list has been scrolled to it. */
const isReached = (link: Element): boolean => {
  link.scrollIntoView({ block: 'nearest' });
  return isInReach(link);
};

const areaLinks = (): readonly Element[] => [...document.querySelectorAll('.preview-areas a')];

const focused = (): string => document.activeElement?.textContent ?? '';

describe('the bar at the top', () => {
  it.each([
    ...Object.values(windows).flatMap((size) => places.map((path) => ({ path, size }))),
    ...[windows.wide, windows.bound].flatMap((size) => screens.map((path) => ({ path, size }))),
  ])('has every area in reach on "$path" at $size.across x $size.down', async ({ path, size }) => {
    expect.hasAssertions();

    await openPreview(path, size);

    expect(areaLinks().map((link) => link.textContent)).toStrictEqual(areas);
    expect(areaLinks().filter((link) => !isInReach(link))).toStrictEqual([]);
    expect(boxOf('.preview-top').top).toBe(0);
    expect(document.documentElement.scrollWidth).toBe(document.documentElement.clientWidth);
  });

  it.each([windows.narrow, windows.phone, windows.lying])(
    'gives its room to a screen at $across x $down, and the list leads to every area',
    async (size) => {
      expect.hasAssertions();

      await openPreview('screens/room', size);
      await userEvent.click(listButton);
      const ways = areas.map((name) => list.getByRole('link', { name }).element());

      expect(ways.filter((link) => !isReached(link))).toStrictEqual([]);
      expect(boxOf('.preview-main').height).toBeGreaterThan(size.down - THREE_ROWS);
    },
  );

  it('stands still from page to page, and marks the area of the open one', async () => {
    expect.hasAssertions();

    await openPreview('', windows.wide);
    const before = areaLinks().map((link) => link.getBoundingClientRect());
    await userEvent.click(bar.getByRole('link', { name: 'Library' }));

    await expect.element(head).toHaveTextContent('Library');

    expect(addressNow()).toBe('library');
    expect(areaLinks().map((link) => link.getBoundingClientRect())).toStrictEqual(before);
    expect(document.querySelector('.preview-areas [aria-current]')?.textContent).toBe('Library');
  });
});

describe('a page that leads to others', () => {
  it.each(gathering)('shows each as a card with a name and a line on "%s", and never a bare name', async (path) => {
    expect.hasAssertions();

    await openPreview(path, windows.wide);
    const cards = [...document.querySelectorAll('.preview-main .preview-page-card')];
    const said = cards.map((card) => card.querySelector('.preview-card-words > span')?.textContent);
    const bare = [...document.querySelectorAll('.preview-main li a')].filter(
      (link) => link.closest('.preview-page-card, .preview-trail') === null,
    );

    expect(cards.length).toBeGreaterThan(0);
    expect(said.filter(Boolean)).toHaveLength(cards.length);
    expect(bare).toStrictEqual([]);
    expect(cards.filter(({ scrollHeight, clientHeight }) => scrollHeight > clientHeight)).toStrictEqual([]);
  });
});

describe('the search', () => {
  it('is found by its key, and opens a page of any area by keyboard alone', async () => {
    expect.hasAssertions();

    await openPreview('screens/room', windows.wide);
    await userEvent.keyboard('/');

    await expect.element(search).toHaveFocus();

    await userEvent.keyboard('preset b{ArrowDown}');

    await expect.poll(focused).toBe('Preset button');

    await userEvent.keyboard('{Enter}');

    await expect.element(head).toHaveTextContent('Preset button');

    expect(addressNow()).toBe('components/preset-button');
  });

  it('has the keyboard again after Escape in what was found', async () => {
    expect.hasAssertions();

    await openPreview('', windows.wide);
    await userEvent.fill(search, 'room');
    await userEvent.keyboard('{ArrowDown}{Escape}');

    await expect.element(search).toHaveFocus();
    await expect.element(search).toHaveValue('');
  });

  it('is emptied by Escape, and says when there is no such page', async () => {
    expect.hasAssertions();

    await openPreview('', windows.wide);
    await userEvent.fill(search, 'no page has this name');

    await expect.element(page.getByText('No page has these words in its name.')).toBeVisible();

    await userEvent.keyboard('{Escape}');

    await expect.element(search).toHaveValue('');
  });
});

describe('the list of an area', () => {
  it('shows the pages of the open area alone, and is walked with the arrows', async () => {
    expect.hasAssertions();

    await openPreview('components/button', windows.wide);

    await expect.element(list.getByRole('link', { name: 'Button' })).toHaveAttribute('aria-current', 'page');

    expect(list.getByRole('link', { name: 'Room' }).elements()).toStrictEqual([]);

    document.querySelector<HTMLElement>('.preview-side [aria-current]')?.focus();
    await userEvent.keyboard('{ArrowDown}');

    expect(focused()).not.toBe('Button');

    await userEvent.keyboard('{ArrowUp}');

    expect(focused()).toBe('Button');
  });

  it('opens on a narrow window with the keyboard in it, and closes by Escape and by its button', async () => {
    expect.hasAssertions();

    await openPreview('components/button', windows.narrow);
    await userEvent.click(listButton);

    await expect.poll(focused).toBe('Button');

    await userEvent.keyboard('{Escape}');

    await expect.element(listButton).toHaveFocus();
    await expect.element(listButton).toHaveAttribute('aria-expanded', 'false');

    await userEvent.click(listButton);
    await userEvent.click(listButton);

    await expect.element(listButton).toHaveAttribute('aria-expanded', 'false');
  });
});
