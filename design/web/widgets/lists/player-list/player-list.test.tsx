// Tests: the rules that the source gives the list.
import '#generated/foundations/tokens.css';
import { h, render } from 'preact';
import { describe, expect, it } from 'vitest';
import { page } from 'vitest/browser';
import { playerListFacts } from '#generated/widgets/lists/player-list.facts.ts';
import { texts } from '#generated/foundations/values.ts';
import { onEachDisplay } from '#testing/displays.ts';
import { columnsOf } from '#testing/line-shape.ts';
import { PlayerList } from './player-list.tsx';
import type { Row } from './player-list.tsx';

const nothing = (): void => {
  // The test looks at the list, not at what it asks for.
};

const GIVEN = {
  observers: 2,
  onAbout: nothing,
  onAddAi: nothing,
  onClose: nothing,
  onColour: nothing,
  onFaction: nothing,
  onFill: nothing,
  onLinks: nothing,
  onMeasure: nothing,
  onObserve: nothing,
  onObservers: nothing,
  onOpen: nothing,
  onReady: nothing,
  onRemove: nothing,
  onSpeed: nothing,
  onTake: nothing,
  onTeam: nothing,
  onTeams: nothing,
} as const;

const MOST = 16;
const ONE_COLUMN = 8;
const ROOMS = playerListFacts.answers.room;

/** The first place is the player's own, the next ones are in turn of every other kind. */
const kindAt = (index: number): Omit<Row, 'place'> => {
  const others = [
    { kind: 'open' },
    { kind: 'closed' },
    { holder: 'computer', kind: 'taken', name: 'AI' },
    { kind: 'taken', name: 'Commander', ping: 212, rating: 1310, speed: 'good', team: 1 },
  ] as const;
  return index === 0
    ? { holder: 'own', host: true, kind: 'taken', name: 'Commander' }
    : (others[index % others.length] ?? { kind: 'open' });
};

const ROWS: readonly Row[] = Array.from({ length: MOST }, (_none, index) => ({ ...kindAt(index), place: index + 1 }));
const COUNTS = ROWS.map(({ place }) => place);

const show = (room: (typeof ROOMS)[number], count: number): HTMLElement => {
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(h(PlayerList, { ...GIVEN, room, rows: ROWS.slice(0, count) }), place);
  return place;
};

const linesIn = (half: Element): readonly Element[] => [...half.querySelectorAll('[data-room]')];

const leftOf = (element: Element): number => element.getBoundingClientRect().left;

/** Where each column of a line begins, from the left edge of its half. One that the room leaves out begins nowhere. */
const columnsIn = (half: Element, line: Element): readonly unknown[] =>
  columnsOf(line).map(({ left, right }) => (left === right ? 'none' : left - leftOf(half)));

const halvesIn = (list: Element): readonly Element[] =>
  [...list.querySelectorAll('ul')].map(({ parentElement }) => parentElement ?? list);

const placesIn = (half: Element): number => half.querySelectorAll('li').length;

/** So much that a wide line has room for a name. */
const ROOMY = { height: 800, width: 1000 };

const rules: Readonly<Record<keyof typeof playerListFacts.rules, () => void>> = {
  'captions-over-values': () => {
    for (const room of ROOMS) {
      for (const count of COUNTS) {
        const halves = halvesIn(show(room, count));
        onEachDisplay((display) => {
          const [captions, ...lines] = halves.flatMap((half) => linesIn(half).map((line) => columnsIn(half, line)));

          expect(lines, `${display}, ${room}, ${String(count)}`).toStrictEqual(lines.map(() => captions));
        });

        expect(halves.flatMap((half) => linesIn(half))).toHaveLength(count + halves.length);
      }
    }
  },
  halves: () => {
    for (const room of ROOMS) {
      for (const count of COUNTS) {
        const list = show(room, count);
        const first = Math.ceil(count / 2);
        const places = count > ONE_COLUMN ? [first, count - first] : [count];

        expect(halvesIn(list).map((half) => placesIn(half))).toStrictEqual(places);
      }
    }
  },
  'head-is-apart': () => {
    for (const room of ROOMS) {
      const list = show(room, MOST);
      const buttons = [...list.querySelectorAll('button')].filter((button) => button.closest('ul') === null);
      const head = buttons.filter(({ ariaLabel, textContent }) =>
        ['Observers 2', texts['players/teams'], texts['players/observe'], texts['players/fill']].includes(
          ariaLabel ?? textContent,
        ),
      );
      onEachDisplay((display) => {
        const captions = Math.min(...halvesIn(list).map((half) => half.getBoundingClientRect().top));
        const lowest = Math.max(...head.map((button) => button.getBoundingClientRect().bottom));

        expect(lowest, `${display}, ${room}`).toBeLessThan(captions);
      });

      expect(head).toHaveLength(['teams', 'observers', 'observe', 'fill'].length);
      expect(new Set(head.map((button) => button.dataset['kind']))).toStrictEqual(new Set(['plain']));
    }
  },
  'numbers-are-no-button': () => {
    for (const room of ROOMS) {
      const list = show(room, MOST);
      const buttons = [...list.querySelectorAll('header + div button')];
      const numbers = [...list.querySelectorAll('header span')].filter(({ textContent }) =>
        /^\d+ of \d+/u.test(textContent),
      );

      expect(numbers).toHaveLength(1);
      expect(numbers.filter((words) => words.closest('button') !== null)).toStrictEqual([]);
      expect(buttons.map(({ textContent }) => textContent)).toStrictEqual([
        texts['players/teams'],
        'Observers2',
        texts['players/observe'],
        texts['players/fill'],
      ]);
    }
  },
};

describe('rules', () => {
  it.each(Object.entries(rules))('%s', async (_name, holds) => {
    expect.hasAssertions();

    await page.viewport(ROOMY.width, ROOMY.height);
    holds();
  });
});
