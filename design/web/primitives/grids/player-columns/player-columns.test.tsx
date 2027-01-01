// The rule that the source gives the columns: what a cell holds moves no other.
import '#generated/foundations/tokens.css';
import { render } from 'preact';
import { describe, expect, it } from 'vitest';
import { page } from 'vitest/browser';
import { playerColumnsFacts } from '#generated/primitives/grids/player-columns.facts.ts';
import { onEachDisplay } from '#testing/displays.ts';
import { columnsOf } from '#testing/line-shape.ts';
import { COLUMN_ORDER } from './column-order.ts';
import { PlayerColumns } from './player-columns.tsx';
import type { Cells } from './player-columns.tsx';

const LONG = 'Much longer than any column of the list has room for, and without an end';

/** Every cell empty, and then each of them too full while the others stay empty. */
const FILLED: readonly { readonly cells: Cells; readonly full: string }[] = [
  { cells: {}, full: 'none' },
  ...COLUMN_ORDER.map((column) => ({ cells: { [column]: LONG }, full: column })),
];

/** So much that a wide line has room for a name. */
const ROOMY = { height: 800, width: 1000 };

const rules: Readonly<Record<keyof typeof playerColumnsFacts.rules, () => void>> = {
  'never-moved': () => {
    onEachDisplay((display) => {
      for (const room of playerColumnsFacts.answers.room) {
        const all = FILLED.map(({ cells, full }) => <PlayerColumns cells={cells} key={full} room={room} />);
        render(all, document.body);
        const [empty, ...full] = [...document.body.children].map((line) => columnsOf(line));

        expect(empty).toHaveLength(COLUMN_ORDER.length);
        expect(full, `${display}, ${room}`).toStrictEqual(full.map(() => empty));
      }
    });
  },
};

describe('rules', () => {
  it.each(Object.entries(rules))('%s', async (_name, holds) => {
    expect.hasAssertions();

    await page.viewport(ROOMY.width, ROOMY.height);
    holds();
  });
});
