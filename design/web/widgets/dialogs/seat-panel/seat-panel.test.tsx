// What the panel of a place promises: nothing in it moves, and it keeps its height while players come and go.
import '#generated/foundations/tokens.css';
import { h, render } from 'preact';
import { describe, expect, it, vi } from 'vitest';
import { page } from 'vitest/browser';
import { texts } from '#generated/foundations/values.ts';
import { onEachDisplay } from '#testing/displays.ts';
import { SeatPanel } from './seat-panel.tsx';

type Given = Parameters<typeof SeatPanel>[0];

const nothing = (): void => {
  // The test looks at the panel, not at what it asks for.
};

const PLACES = 16;
/** So much that no panel is made narrower. */
const ROOMY = { height: 900, width: 1000 };
/** The one place that nobody has. */
const OPEN = 3;
const LAST_TEAM = 8;
const LONG = 'A commander whose name is far longer than any panel of a place has room for';

const OTHERS = Array.from({ length: PLACES - 1 }, (_none, index) => index + 1);

const GIVEN: Given = {
  colour: 'blue',
  faction: 'aeon',
  holder: 'other',
  kind: 'taken',
  name: 'Commander',
  onAi: nothing,
  onClose: nothing,
  onCloseMex: nothing,
  onClosePlace: nothing,
  onColour: nothing,
  onFaction: nothing,
  onMoreAi: nothing,
  onMoveHere: nothing,
  onMoveTo: nothing,
  onOpen: nothing,
  onRemove: nothing,
  onTake: nothing,
  onTeam: nothing,
  place: PLACES,
  places: PLACES,
  team: 1,
};

const shown = (changes: Partial<Given>): HTMLElement => {
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(h(SeatPanel, { ...GIVEN, ...changes }), place);
  const [panel] = place.children;
  if (!(panel instanceof HTMLElement)) {
    throw new TypeError('no panel is shown');
  }
  return panel;
};

const buttonOf = (panel: HTMLElement, words: string): HTMLButtonElement => {
  const button = [...panel.querySelectorAll('button')].find(
    ({ ariaLabel, textContent }) => (ariaLabel ?? textContent) === words,
  );
  if (button === undefined) {
    throw new Error(`no button says "${words}"`);
  }
  return button;
};

/** Where the panel and every button in it stand. */
const lieOf = (panel: HTMLElement): readonly string[] =>
  [panel, ...panel.querySelectorAll('button')].map((piece) => {
    const { height, width, x, y } = piece.getBoundingClientRect();
    return [x, y, width, height].map((side) => Math.round(side)).join(' ');
  });

const teamWords = ['No team', ...Array.from({ length: LAST_TEAM }, (_none, index) => `Team ${String(index + 1)}`)];

describe('the panel of a place', () => {
  it('keeps every button where it is, whatever is chosen or taken', async () => {
    expect.hasAssertions();

    await page.viewport(ROOMY.width, ROOMY.height);
    onEachDisplay((display) => {
      const before = lieOf(shown({}));
      const changes: readonly Partial<Given>[] = [
        { free: [1] },
        { free: OTHERS },
        { team: LAST_TEAM },
        { faction: undefined },
        { colour: 'red', used: ['blue'] },
        { name: LONG },
      ];
      for (const change of changes) {
        expect(lieOf(shown(change)), `${display}: ${Object.keys(change).join(', ')}`).toStrictEqual(before);
      }
    });
  });

  it('shows all teams in one row, inside the panel', () => {
    expect.hasAssertions();

    onEachDisplay((display) => {
      const panel = shown({});
      const cells = teamWords.map((words) => buttonOf(panel, words).getBoundingClientRect());
      const edge = panel.getBoundingClientRect().right;

      expect(new Set(cells.map(({ top }) => top)).size, `on ${display}`).toBe(1);
      expect(Math.max(...cells.map(({ right }) => right)), `on ${display}`).toBeLessThan(edge);
    });
  });

  it('moves a player only to an open place', () => {
    const move = vi.fn<(place: number) => void>();
    const panel = shown({ free: [OPEN], onMoveTo: move });
    buttonOf(panel, 'Place 2').click();
    buttonOf(panel, `Place ${String(OPEN)}`).click();

    expect(move.mock.calls).toStrictEqual([[OPEN]]);
  });

  it('moves another player to an open place', () => {
    const move = vi.fn<(place: number) => void>();
    const others = [{ name: 'M3RT1N99', place: 2 }];
    buttonOf(shown({ kind: 'open', name: undefined, onMoveHere: move, others }), '2 M3RT1N99').click();

    expect(move.mock.calls).toStrictEqual([[2]]);
  });

  it('opens the list of AIs from an open place, before the list is known', () => {
    const asked: string[] = [];
    const more = (): void => {
      asked.push('the list');
    };
    buttonOf(shown({ kind: 'open', name: undefined, onMoreAi: more }), texts['actions/add-ai']).click();

    expect(asked).toStrictEqual(['the list']);
  });

  it('has the whole words of an AI whose name is cut', () => {
    const panel = shown({ ais: [LONG], holder: 'computer' });
    const button = buttonOf(panel, LONG);

    expect(button.title).toBe(LONG);
  });
});
