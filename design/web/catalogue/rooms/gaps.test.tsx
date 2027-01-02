// The buttons under the map stand as far from it as from the lower edge of the screen.
import { describe, expect, it } from 'vitest';
import { boxOf } from '#testing/boxes.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { formOfScreen } from './form-of-screen.ts';
import { roomOn } from './shown-room.ts';

/** What the two gaps may differ by: the halves of a pixel that the middle of the line rounds away. */
const ROUNDED = 1;

const BESIDE = SCREENS.filter(({ high, wide }) => ['small', 'wide'].includes(formOfScreen(wide, high)));

const lowestOf = (pieces: readonly Element[]): number => Math.max(...pieces.map((piece) => boxOf(piece).bottom));
const highestOf = (pieces: readonly Element[]): number => Math.min(...pieces.map((piece) => boxOf(piece).top));

const buttonsUnderMap = (room: Element): readonly Element[] => [
  ...(room.querySelector('nav')?.parentElement?.querySelectorAll('button') ?? []),
];

describe('the line under the map', () => {
  it.each(BESIDE)('has one gap above and below it on $name, $wide x $high', async (glass) => {
    expect.hasAssertions();

    const show = await roomOn(glass);
    const room = show();
    const frame = [...room.querySelectorAll('[role="group"], [role="group"] *')].filter(
      (piece) => piece.closest('svg button, button') === null,
    );
    const buttons = buttonsUnderMap(room);
    const above = highestOf(buttons) - lowestOf(frame);
    const under = glass.high - lowestOf(buttons);

    expect(above).toBeGreaterThan(0);
    expect(Math.abs(above - under)).toBeLessThanOrEqual(ROUNDED);
  });
});
