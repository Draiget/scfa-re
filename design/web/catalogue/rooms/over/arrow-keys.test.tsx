// The arrow keys on a page over the room go to the nearest control on that side, as a gamepad's cross does.
import { describe, expect, it } from 'vitest';
import { userEvent } from 'vitest/browser';
import { roomOn } from '#catalogue/rooms/shown-room.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import { buttonOf } from './pressed-in-room.ts';

const PC: Screen = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 };

const opened = async (): Promise<Element> => {
  const show = await roomOn(PC);
  const room = show({ opens: 'options' });

  await expect.poll(() => room.querySelector('section[data-closes]')).not.toBeNull();

  return room;
};

const nameOfKeys = (): string =>
  document.activeElement?.getAttribute('aria-label') ?? document.activeElement?.textContent ?? '';

describe('the arrow keys on a page over the room', () => {
  it('go to its first control from nowhere, and then to the nearest one on their side', async () => {
    expect.hasAssertions();

    await opened();
    await userEvent.keyboard('{ArrowDown}');

    expect(nameOfKeys()).toBe(texts['actions/back']);

    await userEvent.keyboard('{ArrowDown}');

    expect(nameOfKeys()).toBe(texts['rules/group-game']);

    await userEvent.keyboard('{ArrowRight}');

    expect(nameOfKeys()).toBe(texts['rules/group-teams']);

    await userEvent.keyboard('{ArrowUp}');

    expect(nameOfKeys()).toBe(texts['actions/back']);
  });

  it('reach every option under the edge of the list, and scroll it into view', async () => {
    expect.hasAssertions();

    const room = await opened();
    buttonOf(room, texts['rules/group-game']).focus();
    await userEvent.keyboard('{ArrowDown}'.repeat(room.querySelectorAll('li').length));
    const last = document.activeElement?.getBoundingClientRect();

    expect(document.activeElement?.closest('li')).not.toBeNull();
    expect(last?.bottom).toBeLessThanOrEqual(innerHeight);
  });

  it('left and right stay in the search, where they move between its letters', async () => {
    expect.hasAssertions();

    const room = await opened();
    const field = room.querySelector<HTMLInputElement>('section[data-closes] input');
    field?.focus();
    await userEvent.keyboard('ab{ArrowLeft}c{ArrowRight}{ArrowRight}');

    expect(document.activeElement).toBe(field);
    expect(field?.value).toBe('acb');
  });

  it('stay in the list of an option while it is open', async () => {
    expect.hasAssertions();

    const room = await opened();
    buttonOf(room, 'Victory Condition').click();

    await expect.poll(() => room.querySelector('[role="menu"]')).not.toBeNull();

    const before = nameOfKeys();
    await userEvent.keyboard('{ArrowDown}');

    expect(nameOfKeys()).not.toBe(before);
    expect(document.activeElement?.getAttribute('role')).toBe('menuitemradio');
  });
});
