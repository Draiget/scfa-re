// Whatever can be open over the room has a name, and the name alone opens it, as a reload does: a page, a window on it, a panel.
// What is chosen in an open page outlives a choice of the toolbar.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { press } from './over/pressed-in-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { roomOn } from './shown-room.ts';

const LAPTOP = { high: 768, input: 'pointer', name: 'laptop', wide: 1366 } as const;

const PAGES = ['load', 'maps', 'mods', 'options', 'units'] as const;

const PANELS = [
  'colour.1',
  'faction.2',
  'fill',
  'invite',
  'kick.4',
  'leave',
  'maps.filters',
  'observers',
  'player.4',
  'presets',
  'rename-preset',
  'save-preset',
  'seat.1.ai',
  'seat.1.map',
  'spawn.map',
  'speed.2',
  'swap.4',
  'team.1',
  'teams',
] as const;

const pagesIn = (room: Element): readonly Element[] => [...room.querySelectorAll('section[data-closes]')];
const panelsIn = (room: Element): readonly Element[] => [...room.querySelectorAll('dialog')];

describe('what is open over the room', () => {
  it.each(PAGES)('is a page by the name %s, and Escape closes it', async (opens) => {
    expect.hasAssertions();

    const show = await roomOn(LAPTOP);
    const room = show({ opens });

    await expect.poll(() => pagesIn(room).at(0)?.contains(document.activeElement)).toBe(true);

    await userEvent.keyboard('{Escape}');

    await expect.poll(() => pagesIn(room)).toHaveLength(0);
  });

  it.each(PANELS)('is a window by the name %s, and Escape closes it', async (opens) => {
    expect.hasAssertions();

    const show = await roomOn(LAPTOP);
    const room = show({ opens });

    await expect.poll(() => panelsIn(room)).toHaveLength(1);

    await userEvent.keyboard('{Escape}');

    await expect.poll(() => panelsIn(room)).toHaveLength(0);
  });

  it.each(['nobody', 'seat.99', 'maps.nobody', 'player'])('is nothing wrong by the name %s', async (opens) => {
    expect.hasAssertions();

    const show = await roomOn(LAPTOP);
    const room = show({ opens });

    await expect.poll(() => room.querySelector('h1')).not.toBeNull();

    expect(panelsIn(room)).toHaveLength(0);
  });

  it('keeps a mod that was switched on when the faction changes', async () => {
    expect.hasAssertions();

    const show = await roomOn(LAPTOP);
    const room = show({ opens: 'mods' });
    const before = pagesIn(room).at(0);
    await press(room, 'Longer Days, ');
    await press(room, texts['mods/switch-on']);

    expect(before?.textContent).toContain('5 switched on');

    show({ faction: 'cybran', opens: 'mods' });

    expect(pagesIn(room).at(0)).toBe(before);
    expect(before?.textContent).toContain('5 switched on');
  });
});
