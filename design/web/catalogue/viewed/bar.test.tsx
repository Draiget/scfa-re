// The second bar of a screen cuts nothing off: what has no room in one row goes into a second one. A usual computer and a
// Television, where the tools are larger and the window is not wider for them, have one row.
import { describe, expect, it } from 'vitest';
import { openPreview } from './open-preview.ts';

const ONE = [
  { across: 1512, name: 'a small MacBook' },
  { across: 1536, name: 'a laptop at 125 %' },
  { across: 1680, name: 'an old office screen' },
  { across: 1920, name: 'a PC' },
  { across: 2560, name: 'a wide PC' },
  { across: 3840, name: 'a television' },
];
const SOME = [
  { across: 820, name: 'a tablet' },
  { across: 1024, name: 'a tablet held sideways' },
  { across: 1280, name: 'a small laptop' },
  { across: 1366, name: 'a laptop' },
  { across: 1440, name: 'a MacBook' },
];
const DOWN = 900;

/** Fewer tools than this are not the whole bar. */
const TOOLS = 15;
/** The middles of two tools in one row differ by less than half of this. */
const ROW = 8;

/** The tools of the bar, those within a group too. */
const tools = (): readonly DOMRect[] =>
  [...document.querySelectorAll('.preview-bar :is(button, select, input, output)')]
    .filter((tool) => tool.checkVisibility())
    .map((tool) => tool.getBoundingClientRect());

const isCut = ({ left, right }: Readonly<DOMRect>): boolean => left < 0 || right > document.documentElement.clientWidth;
const rowsOf = (boxes: readonly Readonly<DOMRect>[]): number =>
  new Set(boxes.map(({ bottom, top }) => Math.round((top + bottom) / ROW))).size;

describe('the second bar of a screen', () => {
  it.each([...SOME, ...ONE])('cuts no tool off in a window as wide as $name, $across', async ({ across }) => {
    expect.hasAssertions();

    await openPreview('screens/room?screen=tv', { across, down: DOWN });

    expect(tools().length).toBeGreaterThan(TOOLS);
    expect(tools().filter((box) => isCut(box))).toStrictEqual([]);

    const row = document.querySelector('.preview-tools');

    expect(row?.scrollWidth).toBe(row?.clientWidth);
  });

  it.each(ONE)('has one row in a window as wide as $name, $across', async ({ across }) => {
    expect.hasAssertions();

    await openPreview('screens/room?screen=tv', { across, down: DOWN });

    expect(rowsOf(tools())).toBe(1);
  });
});
