// When the list at the left is in view: open beside a text, folded away beside a screen, over the page on a narrow window.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { design } from '#catalogue/design.ts';
import { openPreview } from './open-preview.ts';
import told from './navigation.json' with { type: 'json' };

const { windows } = told;
const TEXT = 'components/button';
const SCREEN = 'screens/room';

const PAGES = new Set(design.screens.filter(({ kind }) => kind === 'screen').map(({ name }) => name));

const listButton = page.getByRole('button', { name: /^(?:Screens|Library)$/u });

const widthOf = (selector: string): number => document.querySelector(selector)?.getBoundingClientRect().width ?? 0;
const isOpen = (): boolean => widthOf('.preview-side') > 0;
/** It takes no room from the page. */
const isOver = (): boolean => widthOf('.preview-main') === widthOf('.preview');

describe('the list at the left', () => {
  it.each([
    { open: true, over: false, path: TEXT, size: windows.wide },
    { open: true, over: false, path: TEXT, size: windows.bound },
    { open: false, over: true, path: TEXT, size: windows.narrow },
    { open: false, over: true, path: SCREEN, size: windows.wide },
    { open: false, over: true, path: SCREEN, size: windows.phone },
  ])('is open $open on "$path" at $size.across', async ({ open, over, path, size }) => {
    expect.hasAssertions();

    await openPreview(path, size);

    expect({ open: isOpen(), over: isOver() }).toStrictEqual({ open, over });
  });

  it('opens over a narrow page, and goes when another page is picked', async () => {
    expect.hasAssertions();

    await openPreview(SCREEN, windows.narrow);
    await userEvent.click(listButton);

    await expect.poll(() => [isOpen()]).toStrictEqual([true]);

    expect([isOver()]).toStrictEqual([true]);

    await userEvent.click(page.getByRole('link', { name: /^Matchmaking/u }));

    await expect.element(page.getByRole('heading', { level: 1 })).toHaveTextContent('Matchmaking');

    expect([isOpen()]).toStrictEqual([false]);
  });

  it('has one row for each page of the game and none for a window, and each row is a link from side to side', async () => {
    expect.hasAssertions();

    await openPreview('screens', windows.wide);
    const rows = [...document.querySelectorAll('.preview-pages li')];
    const links = [...document.querySelectorAll('.preview-pages li > a')];
    const names = links.map((link) => link.querySelector('span')?.textContent);

    expect(new Set(names)).toStrictEqual(PAGES);
    expect(names).toHaveLength(PAGES.size);
    expect(links.map(({ clientWidth }) => clientWidth)).toStrictEqual(rows.map(({ clientWidth }) => clientWidth));
    expect(document.querySelectorAll('.preview-pages :is(button, ul ul)')).toHaveLength(0);
  });

  it('marks the page that the open window lies over', async () => {
    expect.hasAssertions();

    await openPreview('screens/room-maps', windows.wide);

    expect(document.querySelector('.preview-pages [aria-current]')?.textContent).toBe('Room');
  });

  it('is folded away on the next screen, and stays beside a text as somebody has left it', async () => {
    expect.hasAssertions();

    await openPreview(SCREEN, windows.wide);
    await userEvent.click(listButton);
    await userEvent.click(page.getByRole('link', { name: 'Library' }));
    await userEvent.click(listButton);

    expect([isOpen()]).toStrictEqual([false]);

    history.back();

    await expect.poll(() => document.querySelector('[data-stage]') !== null).toBeTruthy();

    expect([isOpen()]).toStrictEqual([false]);
  });
});
