// The rules that the source gives a line of the list. What holds for every part is proven in the test of all parts.
import '#generated/foundations/tokens.css';
import { h, render } from 'preact';
import type { ComponentChild } from 'preact';
import { describe, expect, it, vi } from 'vitest';
import { page } from 'vitest/browser';
import { playerRowFacts } from '#generated/components/data-display/player-row.facts.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { onEachDisplay } from '#testing/displays.ts';
import { columnsOf, shapeOf } from '#testing/line-shape.ts';
import type { LineShape } from '#testing/line-shape.ts';
import styles from '#testing/place.module.css';
import { PlayerRow } from './player-row.tsx';

const nothing = (): void => {
  // The test looks at the line, not at what it asks for.
};

const TAKEN: PlayerRowProperties = {
  colour: 'blue',
  kind: 'taken',
  name: 'Commander',
  onAbout: nothing,
  onAddAi: nothing,
  onClose: nothing,
  onColour: nothing,
  onFaction: nothing,
  onOpen: nothing,
  onReady: nothing,
  onRemove: nothing,
  onSpeed: nothing,
  onTake: nothing,
  onTeam: nothing,
  ping: 38,
  place: 1,
  rating: 1310,
  room: 'wide',
  speed: 'good',
  team: 1,
};

const FAULTS = ['pushed-in', 'cut-corners', 'thick-line', 'taller', 'moved-columns'] as const;
const YES_OR_NO = [false, true] as const;

type Marks = readonly Partial<PlayerRowProperties>[];

const withAndWithout = (known: Marks, flag: 'host' | 'lit' | 'ready' | 'still'): Marks =>
  known.flatMap((marks) => YES_OR_NO.map((isSet) => ({ ...marks, [flag]: isSet })));

/** Every answer to every flag, with every answer to the others. */
const HOSTED = withAndWithout(withAndWithout([{}], 'host'), 'lit');
const MARKED = withAndWithout(withAndWithout(HOSTED, 'ready'), 'still');

const { holder: holders, kind: kinds, link: links, room: rooms } = playerRowFacts.answers;

/** Every kind of line that a room can show. */
const LINES = kinds.flatMap((kind) =>
  holders.flatMap((holder) =>
    links.flatMap((link) => MARKED.map((marks): PlayerRowProperties => ({ ...TAKEN, ...marks, holder, kind, link }))),
  ),
);

const show = (lines: ComponentChild): readonly HTMLElement[] => {
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(lines, place);
  return [...place.children].filter((line) => line instanceof HTMLElement);
};

const only = (given: PlayerRowProperties): HTMLElement => {
  const [line] = show(h(PlayerRow, given));
  if (line === undefined) {
    throw new Error('no line is shown');
  }
  return line;
};

const pieceOf = (line: HTMLElement, words: string): HTMLElement => {
  const piece = [...line.querySelectorAll('span')].findLast(({ textContent }) => textContent === words);
  if (piece === undefined) {
    throw new Error(`"${words}" does not stand in the line`);
  }
  return piece;
};

const spoil = (line: HTMLElement, fault: (typeof FAULTS)[number]): void => {
  line.classList.add(styles[fault] ?? '');
};

const isCut = ({ clientWidth, scrollWidth }: HTMLElement): boolean => scrollWidth > clientWidth;

/** Whether it lies where its line can be seen. */
const isSeen = (piece: HTMLElement): boolean => {
  const around = piece.parentElement?.getBoundingClientRect();
  return around !== undefined && piece.getBoundingClientRect().top < around.bottom;
};

const saysHowSeen = (name: HTMLElement, note: HTMLElement): string =>
  [isSeen(note) ? 'note' : 'no note', isCut(name) ? 'cut' : 'whole'].join(', ');

const MOST_LETTERS = 150;

/** Names from one letter to far more than the line has room for. */
const NAMES = Array.from({ length: MOST_LETTERS }, (_none, letters) => 'W'.repeat(letters + 1));

const HIGH = 0.1;
const HALF = 0.5;
const LOW = 0.9;
const HEIGHTS = [HIGH, HALF, LOW];

/** Points all over the line, in each of its columns but those of the two buttons. */
const pointsOn = (line: HTMLElement): readonly Element[] => {
  const { height, top } = line.getBoundingClientRect();
  const buttons = new Set(['Add AI', 'Close the place']);
  const taken = [...line.querySelectorAll('button')]
    .filter((button) => buttons.has(button.ariaLabel ?? button.textContent))
    .map((button) => button.getBoundingClientRect());
  return columnsOf(line)
    .map(({ left, right }) => left + (right - left) * HALF)
    .filter((x) => x > 0 && !taken.some(({ left, right }) => x >= left && x <= right))
    .flatMap((x) => HEIGHTS.map((part) => document.elementFromPoint(x, top + height * part)))
    .filter((hit) => hit !== null);
};

/** So much that a wide line has room for a name. */
const ROOMY = { height: 800, width: 1000 };

/** The shape without the place of its words, which a picture before them moves. */
const sameButWord = (shape: LineShape): LineShape => ({ ...shape, contents: [shape.contents[0] ?? -1] });

const rules: Readonly<Record<keyof typeof playerRowFacts.rules, () => void>> = {
  'name-last': () => {
    const seen = NAMES.map((name) => {
      const line = only({ ...TAKEN, holder: 'own', host: true, name, room: 'middle' });
      return saysHowSeen(pieceOf(line, name), pieceOf(line, 'You, Host'));
    });

    expect([...new Set(seen)]).toStrictEqual(['note, whole', 'no note, whole', 'no note, cut']);
  },
  'same-columns': () => {
    for (const room of rooms) {
      const lines = show(LINES.map((line, index) => h(PlayerRow, { ...line, key: index, room })));
      onEachDisplay((display) => {
        // A human taken line carries the place of a picture and a flag before its name; the columns themselves never move.
        const shapes = lines.map((line) => shapeOf(line));
        const marked = LINES.map((line) => line.kind === 'taken' && line.holder !== 'computer');
        const differing = new Set(shapes.map((shape) => JSON.stringify(sameButWord(shape))));

        expect([...differing], `${display}, ${room}`).toHaveLength(1);

        for (const withPlace of [true, false]) {
          const inGroup = shapes.filter((_shape, index) => marked[index] === withPlace);
          const [first, ...rest] = inGroup;

          expect(rest, `${display}, ${room}, ${withPlace ? 'with a place' : 'without'}`).toStrictEqual(
            rest.map(() => first),
          );
        }
      });
    }
  },
  'whole-line': () => {
    for (const room of rooms) {
      const taken = vi.fn<() => void>();
      const points = pointsOn(only({ ...TAKEN, kind: 'open', onTake: taken, room }));
      for (const point of points) {
        point.closest('button')?.click();
      }

      expect(points.length).toBeGreaterThan(HEIGHTS.length);
      expect(taken).toHaveBeenCalledTimes(points.length);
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

describe('the shape of a line', () => {
  it.each(FAULTS)('is another one when it is %s', (fault) => {
    const line = only({ ...TAKEN, holder: 'own' });
    const right = shapeOf(line);
    spoil(line, fault);

    expect(shapeOf(line)).not.toStrictEqual(right);
  });
});
