// The second bar of a screen cuts nothing off: what has no room in one row goes into a second one. A usual computer and a
// Television, where the tools are larger and the window is not wider for them, have one row.
import { describe, expect, it } from 'vitest';
import { openPreview } from './open-preview.ts';

const ONE = [1512, 1536, 1680, 1920, 2560, 3840];
const SOME = [820, 1024, 1280, 1366, 1440];
const DOWN = 900;

/** The tools of the bar, those within a group too. */
const tools = (): readonly DOMRect[] =>
  [...document.querySelectorAll('.preview-bar :is(button, select, input, output)')]
    .filter((tool) => tool.checkVisibility())
    .map((tool) => tool.getBoundingClientRect());

const isCut = ({ left, right }: Readonly<DOMRect>): boolean => left < 0 || right > document.documentElement.clientWidth;
const rowsOf = (boxes: readonly DOMRect[]): number =>
  new Set(boxes.map(({ bottom, top }) => Math.round((top + bottom) / 8))).size;

describe('the second bar of a screen', () => {
  it.each([...SOME, ...ONE])('cuts no tool off in a window of %i', async (across) => {
    expect.hasAssertions();

    await openPreview('screens/room?screen=tv', { across, down: DOWN });

    expect(tools().length).toBeGreaterThan(15);
    expect(tools().filter((box) => isCut(box))).toStrictEqual([]);

    const row = document.querySelector('.preview-tools');

    expect(row?.scrollWidth).toBe(row?.clientWidth);
  });

  it.each(ONE)('has one row in a window of %i', async (across) => {
    expect.hasAssertions();

    await openPreview('screens/room?screen=tv', { across, down: DOWN });

    expect(rowsOf(tools())).toBe(1);
  });
});
