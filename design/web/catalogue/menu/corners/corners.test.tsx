// What the bar and the foot of the main menu open over it, and what stays changed when it is closed.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { heardFrom } from '#catalogue/menu/heard-from.ts';
import { PIXEL, rectOf, shown } from '#catalogue/menu/shown-menu.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { ASIDES } from '#catalogue/menu/ways.ts';
import { ACCOUNTS, NOTICES, SERVERS } from './words-of-corners.ts';

const PC = { high: 960, input: 'pointer', name: 'PC', wide: 1920 } as const;
const PHONE = { high: 844, input: 'touch', name: 'phone', wide: 390 } as const;

const press = async (name: RegExp | string): Promise<void> => {
  await userEvent.click(page.getByRole('button', { name }));
};

const choose = async (name: RegExp | string): Promise<void> => {
  await userEvent.click(page.getByRole('menuitemradio', { name }));
};

const windowOver = (place: HTMLElement): HTMLDialogElement | null => place.querySelector('dialog');

const BELL = /^Notifications/u;
const ACCOUNT = /^SergiusDu/u;
const MORE = /^More/u;
/** Narrower than this, the seldom needed actions of the bar stand behind More. */
const FOLDED = 1340;

describe('the corners of the main menu', () => {
  it('take the count off the bell once its notices are read', async () => {
    expect.hasAssertions();

    await shown(PC);

    await expect
      .element(page.getByRole('button', { name: `${texts['menu/notifications']} ${String(NOTICES.length)}` }))
      .toBeVisible();

    await press(BELL);

    await expect.element(page.getByText('WinoGarcia is online')).toBeVisible();

    await userEvent.keyboard('{Escape}');

    await expect.element(page.getByRole('button', { exact: true, name: texts['menu/notifications'] })).toBeVisible();
  });

  it('name the server that was chosen in the foot', async () => {
    expect.hasAssertions();

    const place = await shown(PC);
    await press(/^FA Forever, connected/u);
    await choose(SERVERS[1]);

    await expect.poll(() => place.querySelector('footer')?.textContent).toContain(SERVERS[1]);
    expect(windowOver(place)).toBeNull();
  });

  it('carry the name of the account that was switched to', async () => {
    expect.hasAssertions();

    const place = await shown(PC);
    await press(ACCOUNT);
    await choose('Switch account');
    await choose(ACCOUNTS[1]);

    await expect.poll(() => place.querySelector('header')?.textContent).toContain(ACCOUNTS[1]);
  });

  it('say that nobody is signed in after signing out', async () => {
    expect.hasAssertions();

    const place = await shown(PC);
    await press(ACCOUNT);
    await choose('Sign out');
    await userEvent.keyboard('{Escape}');

    await expect.poll(() => place.querySelector('header')?.textContent).toContain(texts['menu/not-signed-in']);
  });

  it('keep the keys inside the window and give them back after it', async () => {
    expect.hasAssertions();

    const place = await shown(PC);
    await press(texts['menu/exit-game']);

    expect(windowOver(place)?.querySelector(':focus')).toBe(document.activeElement);

    await userEvent.keyboard('{Escape}');

    expect(windowOver(place)).toBeNull();
    await expect.element(page.getByRole('button', { name: texts['menu/exit-game'] })).toHaveFocus();
  });

  it.each(SCREENS)('open the account whole on $name', async ({ high, wide, ...screen }) => {
    expect.hasAssertions();

    const place = await shown({ ...screen, high, wide });
    await press(ACCOUNT);
    const { bottom, left, right, top } = rectOf(place, 'dialog section');

    expect([Math.min(left, top) >= -PIXEL, right <= wide + PIXEL, bottom <= high + PIXEL]).toStrictEqual([
      true,
      true,
      true,
    ]);
  });

  it.each(SCREENS.filter((screen) => screen.wide < FOLDED))(
    'hold what the bar has no button for on $name',
    async (screen) => {
      expect.hasAssertions();

      const place = await shown(screen);
      await press(MORE);

      const ways = [...place.querySelectorAll('[role="menuitemradio"]')].map(({ textContent }) => textContent);

      expect(ways).toStrictEqual(
        expect.arrayContaining([...ASIDES.map(({ label }) => label), texts['menu/exit-game']]),
      );
    },
  );

  it('ask before the game ends when it is left by way of more', async () => {
    expect.hasAssertions();

    const place = await shown(PHONE);
    await press(MORE);
    await choose(texts['menu/exit-game']);

    await expect.poll(() => windowOver(place)?.textContent).toContain(texts['menu-games/exit-question']);
  });

  it('lead back to the room that stands open behind the menu', async () => {
    expect.hasAssertions();

    const heard = heardFrom();
    await shown(PC, undefined, true);
    await press(texts['menu/back-to-room']);

    await expect.poll(() => heard).toContainEqual({ opens: { options: {}, path: 'screens/room' } });
  });
});
