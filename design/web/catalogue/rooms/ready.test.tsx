// Ready in the whole room: said or taken back in any way, it says so, and nothing in the room moves.
import { h, render } from 'preact';
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import stage from '#catalogue/stage.module.css';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { HeldRoom } from './held-room.tsx';
import { ROOMS, formOfScreen, roomsOfScreen } from './form-of-screen.ts';
import { SCREEN_OF } from '#testing/listed-screens.ts';

const PLACES = 8;
const LABEL = texts['players/ready'];

/** The room on a screen, and its Ready. */
interface Shown {
  readonly button: HTMLElement;
  readonly room: HTMLElement;
}

const show = async (name: string, viewer: 'guest' | 'host' = 'host'): Promise<Shown> => {
  const screen = SCREEN_OF.get(name);
  if (screen === undefined) {
    throw new TypeError(`there is no screen ${name}`);
  }
  const { high, input, wide } = screen;
  await page.viewport(wide, high);
  const form = formOfScreen(wide, high);
  Object.assign(document.documentElement.dataset, { input, motion: 'full', space: ROOMS[form].space });
  const room = document.createElement('div');
  document.body.replaceChildren(room);
  const look = {
    faction: 'uef',
    form,
    places: PLACES,
    rooms: roomsOfScreen(wide, high),
    situation: 'filled',
    viewer,
  } as const;
  render(h('div', { class: stage['screen'] }, h(HeldRoom, look)), room);
  await document.fonts.ready;
  const button = room.querySelector<HTMLElement>(`footer button[aria-label="${LABEL}"]`);
  if (button === null) {
    throw new TypeError('the room has no Ready');
  }
  return { button, room };
};

/** The words of the reason in the foot change with it, and only they: the line and the button that hold them are pieces. */
const LAUNCH_WORDS = 'footer button[aria-label^="Launch"] *';
const REASONS: ReadonlySet<string> = new Set(['You are not ready yet', 'Waiting for M3RT1N99']);
const isReason = ({ childElementCount, textContent }: Element): boolean =>
  childElementCount === 0 && REASONS.has(textContent);

/** Where every piece of the room stands. What only lights up, and the hook in a box, is not a piece. */
const boxesOf = (room: Element): readonly string[] =>
  [...room.querySelectorAll('main *')]
    .filter((piece) => piece.closest('svg, [data-light]') === null && !isReason(piece))
    .map((piece) => {
      const { height, width, x, y } = piece.getBoundingClientRect();
      // Inside Launch the words stand about its middle, so a longer reason makes their frame wider and moves none of them.
      const across = piece.closest(LAUNCH_WORDS) === null ? [x, width] : [x + width / 2];
      return `${piece.tagName} ${piece.childElementCount === 0 ? piece.textContent : ''} ${[...across, y, height].join(' ')}`;
    });

const saidBy = ({ button, room }: Shown): readonly (string | null | undefined)[] => [
  button.getAttribute('aria-pressed'),
  room.querySelector(`li button[role="checkbox"][aria-label="${LABEL}"]`)?.getAttribute('aria-checked'),
];

/** Each way to say it. */
const ways: readonly (readonly [string, (shown: Shown) => Promise<void> | void])[] = [
  [
    'a press',
    ({ button }): void => {
      button.click();
    },
  ],
  [
    'Enter',
    async ({ button }): Promise<void> => {
      button.focus();
      await userEvent.keyboard('{Enter}');
    },
  ],
  [
    'the tick in the list',
    ({ room }): void => {
      room.querySelector<HTMLElement>(`li button[role="checkbox"][aria-label="${LABEL}"]`)?.click();
    },
  ],
  [
    'the space bar',
    async ({ button }): Promise<void> => {
      button.focus();
      await userEvent.keyboard(' ');
    },
  ],
];

/** The same way twice: it says it, and takes it back. */
const isSaidBy = async (act: (shown: Shown) => Promise<void> | void, shown: Shown, said: string): Promise<void> => {
  await act(shown);

  await expect.poll(() => saidBy(shown)).toStrictEqual([said, said]);
};

const SCREENS_AND_WAYS = [...SCREEN_OF.keys()].flatMap((name) => ways.map(([way, act]) => ({ act, name, way })));

const deskOf = (): string => {
  const desk = [...SCREEN_OF.keys()].find((name) => name.startsWith('1600x900'));
  if (desk === undefined) {
    throw new TypeError('there is no desk screen');
  }
  return desk;
};

describe('the Ready of a guest', () => {
  it('is said and taken back by the foot press, in his own row', async () => {
    expect.hasAssertions();

    const shown = await show(deskOf(), 'guest');

    expect(saidBy(shown)).toStrictEqual(['false', 'false']);

    await isSaidBy(
      ({ button }): void => {
        button.click();
      },
      shown,
      'true',
    );
    await isSaidBy(
      ({ button }): void => {
        button.click();
      },
      shown,
      'false',
    );
  });
});

describe('the Ready of a room', () => {
  it.each(SCREENS_AND_WAYS)('is said and taken back by $way on a $name, and nothing moves', async ({ act, name }) => {
    expect.hasAssertions();

    const shown = await show(name);
    const before = boxesOf(shown.room);

    expect(saidBy(shown)).toStrictEqual(['false', 'false']);

    await isSaidBy(act, shown, 'true');

    expect(boxesOf(shown.room)).toStrictEqual(before);

    await isSaidBy(act, shown, 'false');

    expect(boxesOf(shown.room)).toStrictEqual(before);
  });
});

/** The lit face lies over the dark one; its light comes and goes. */
const lightOf = ({ button }: Shown): CSSStyleDeclaration => {
  const light = button.querySelector('[data-light]');
  if (light === null) {
    throw new TypeError('Ready has no light');
  }
  return getComputedStyle(light);
};

const pulsesOf = ({ button }: Shown): readonly Animation[] => button.getAnimations({ subtree: true });

/** How much red, green and blue a colour has. */
const partsOf = (colour: string): readonly number[] => [...colour.matchAll(/[\d.]+/gu)].map(([part]) => Number(part));

const seenAt = (shown: Shown, share: number): number => {
  for (const pulse of pulsesOf(shown)) {
    pulse.pause();
    pulse.currentTime = Number(pulse.effect?.getTiming().duration) * share;
  }
  return Number(lightOf(shown).opacity);
};

/** How much of the green light stays at the far end of its breath. */
const DIMMED = 0.7;

/** What colour the light has: most green is green, red and green without blue is yellow. */
const hueOf = (shown: Shown): string => {
  const [red = 0, green = 0, blue = 0] = partsOf(lightOf(shown).backgroundColor);
  if (green > Math.max(red, blue)) {
    return 'green';
  }
  return Math.min(red, green) > blue ? 'yellow' : 'another';
};

/** How long the light goes one way. */
const halfOf = (shown: Shown): number => Number(pulsesOf(shown)[0]?.effect?.getTiming().duration);

describe('the light of Ready', () => {
  it.each(['host', 'guest'] as const)(
    'blinks yellow and fast until he is ready, and then breathes softly in green: %s',
    async (viewer) => {
      expect.hasAssertions();

      const shown = await show(deskOf(), viewer);
      const calls = halfOf(shown);

      expect(hueOf(shown)).toBe('yellow');
      expect(pulsesOf(shown).map(({ playState }) => playState)).toStrictEqual(['running']);

      expect([seenAt(shown, 0), seenAt(shown, 1 - Number.EPSILON)]).toStrictEqual([1, expect.closeTo(0)]);

      shown.button.click();

      await expect.poll(() => halfOf(shown)).toBeGreaterThan(calls * 2);

      expect([hueOf(shown), seenAt(shown, 0), seenAt(shown, 1 - Number.EPSILON)]).toStrictEqual([
        'green',
        1,
        expect.closeTo(DIMMED),
      ]);
    },
  );

  it('stands still for who asks for less motion', async () => {
    expect.hasAssertions();

    const shown = await show(deskOf());
    document.documentElement.dataset['motion'] = 'reduced';

    await expect.poll(() => pulsesOf(shown)).toStrictEqual([]);

    expect(Number(lightOf(shown).opacity)).toBe(1);
  });
});
