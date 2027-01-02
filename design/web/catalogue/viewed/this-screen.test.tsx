// A page that fills the window is drawn for the screen before the viewer, and says for which one.
import { describe, expect, it, vi } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { addressNow, openPreview } from './open-preview.ts';
import { drawnAgain } from './picture.ts';
import { HIS, MONITOR, window as opened } from './this-screen.json';
import { sitBefore } from './viewer.ts';

const ROOM = 'screens/room';
const ABOUT = `${ROOM}?about=open`;

const sizes = page.getByRole('combobox', { name: 'size' });
const scaleNow = page.getByRole('status', { name: 'Scale now' });
const own = page.getByRole('spinbutton', { name: 'Your screen' });
const line = page.getByRole('complementary').getByRole('status');

const drawnOn = (): string | undefined => document.querySelector<HTMLElement>('.preview-room')?.dataset['screen'];
/** Nothing but fingers on the screen, and no other question of a style sheet is answered with yes. */
const onlyFingers = (query: string): EventTarget & { readonly matches: boolean } =>
  Object.assign(new EventTarget(), { matches: query.includes('coarse') });
const first = (): string | undefined => sizes.element().querySelector('option')?.textContent;
const scaleIn = async (size: { readonly across: number; readonly down: number }): Promise<string> => {
  await openPreview(ROOM, size);
  await drawnAgain();
  return scaleNow.element().textContent;
};

describe('this screen', () => {
  it('is a TV where the system shows so much, and is the first size of all', async () => {
    expect.hasAssertions();

    sitBefore(HIS);
    await openPreview(ABOUT, opened.wide);

    await expect.element(page.getByRole('button', { name: 'TV' })).toHaveAttribute('aria-pressed', 'true');
    await expect.element(line).toHaveTextContent(HIS.says);

    expect([drawnOn(), first(), addressNow()]).toStrictEqual(['tv', 'This screen, 46 inches', ABOUT]);
  });

  it('has the inches that somebody types, and keeps them', async () => {
    expect.hasAssertions();

    sitBefore(HIS);
    await openPreview(ABOUT, opened.wide);
    await userEvent.fill(own, String(MONITOR.typed));

    await expect.element(line).toHaveTextContent(MONITOR.says);

    await openPreview(ROOM, opened.wide);

    expect([drawnOn(), first()]).toStrictEqual([MONITOR.id, 'This screen, 32 inches']);
  });

  it('gives a smaller window writing of the same size, and less of the page', async () => {
    expect.hasAssertions();

    sitBefore(MONITOR);
    const whole = await scaleIn(opened.wide);

    expect(whole).toBe(MONITOR.scale);
    await expect(scaleIn(opened.smaller)).resolves.toBe(whole);
  });

  it('is a phone where it has that size and nothing but fingers on it', async () => {
    expect.hasAssertions();

    sitBefore({ size: [opened.phone.across, opened.phone.down] });
    vi.stubGlobal('matchMedia', onlyFingers);
    await openPreview(ROOM, opened.phone);

    expect([drawnOn()]).toStrictEqual(['pixel10']);
  });
});
