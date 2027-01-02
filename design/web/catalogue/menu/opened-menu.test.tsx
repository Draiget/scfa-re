// Whatever can be open in the menu has a name, and the name alone opens it, as a reload does: a page, and a window on a page.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { shown } from './shown-menu.ts';

const LAPTOP = { high: 768, input: 'pointer', name: 'laptop', wide: 1366 } as const;

const WINDOWS = [
  'account',
  'accounts',
  'games.filters',
  'games.host',
  'games.join.7',
  'games.look',
  'games.observe.7',
  'games.sort',
  'look',
  'notices',
  'quit',
  'server',
] as const;

const windowsIn = (menu: Element): readonly Element[] => [...menu.querySelectorAll('dialog')];

describe('what is open in the menu', () => {
  it.each(WINDOWS)('is a window by the name %s, and Escape closes it', async (opens) => {
    expect.hasAssertions();

    const menu = await shown(LAPTOP, opens);

    await expect.poll(() => windowsIn(menu)).toHaveLength(1);

    await userEvent.keyboard('{Escape}');

    await expect.poll(() => windowsIn(menu)).toHaveLength(0);
  });

  it.each(['nobody', 'games.nobody', 'games.join.99'])('is nothing wrong by the name %s', async (opens) => {
    expect.hasAssertions();

    const menu = await shown(LAPTOP, opens);

    await expect.poll(() => menu.querySelector('button')).not.toBeNull();

    expect(windowsIn(menu)).toHaveLength(0);
  });
});
