// Tests: the rules that the source gives the talk.
import '#generated/foundations/tokens.css';
import { h, render } from 'preact';
import type { JSX } from 'preact';
import { describe, expect, it, vi } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { texts } from '#generated/foundations/values.ts';
import styles from '#testing/place.module.css';
import { ChatLine } from '#parts/components/data-display/chat-line/chat-line.tsx';
import { ChatBox } from './chat-box.tsx';

const MANY = 60;
/** Each rest that a height may leave below a whole number of lines. */
const LEAST = 300;
const HEIGHTS = Array.from({ length: 24 }, (_none, more) => LEAST + more);
const WIDE = 600;
/** What rounding to the points of the glass may move a line by. */
const ROUNDED = 1;
const LABEL = texts['players/chat'];

const nothing = (): void => {
  // The test looks at the lines, not at what is asked for.
};

const linesOf = (count: number): readonly JSX.Element[] =>
  Array.from({ length: count }, (_none, index) => <ChatLine key={index} text={`Line ${String(index)}`} />);

/** The box as high as the window, so that its lines are more than it shows; asked again it gets further lines. */
const talkOf = (): {
  readonly say: ReturnType<typeof vi.fn<(text: string) => void>>;
  readonly show: (count: number) => void;
} => {
  const place = document.createElement('div');
  place.className = styles['window'] ?? '';
  document.body.replaceChildren(place);
  const say = vi.fn<(text: string) => void>();
  const show = (count: number): void => {
    render(h(ChatBox, { children: linesOf(count), label: LABEL, onNewest: nothing, onSay: say }), place);
  };
  return { say, show };
};

const log = (): HTMLElement => {
  const found = page.getByRole('log', { name: LABEL }).element();
  if (!(found instanceof HTMLElement)) {
    throw new TypeError('the talk has no log');
  }
  return found;
};

const belowTheFold = ({ clientHeight, scrollHeight, scrollTop }: HTMLElement): number =>
  Math.round(scrollHeight - clientHeight - scrollTop);

/** The lines that an edge of the log cuts. */
const cutIn = (around: HTMLElement): readonly string[] => {
  const { bottom, top } = around.getBoundingClientRect();
  return [...around.querySelectorAll('p')]
    .filter((line) => {
      const box = line.getBoundingClientRect();
      const isAt = (edge: number): boolean => box.top < edge - ROUNDED && box.bottom > edge + ROUNDED;
      return isAt(top) || isAt(bottom);
    })
    .map((line) => line.textContent);
};

const newest = page.getByRole('button', { name: texts['players/newest-messages'] });
const field = page.getByRole('textbox', { name: texts['players/write-to-room'] });
const send = page.getByRole('button', { name: texts['players/send'] });

describe('the lines of the talk', () => {
  it('are a log that the keys reach and scroll', async () => {
    expect.hasAssertions();

    talkOf().show(MANY);

    expect(log()).not.toHaveAttribute('tabindex');

    await userEvent.tab();

    expect(document.activeElement).toBe(log());

    await userEvent.keyboard('{PageUp}');
    await vi.waitFor(() => {
      expect(belowTheFold(log())).toBeGreaterThan(0);
    });
  });

  it('stay at the newest while it is in view', async () => {
    expect.hasAssertions();

    const { show } = talkOf();
    show(MANY);

    expect(log().scrollHeight).toBeGreaterThan(log().clientHeight);
    expect(belowTheFold(log())).toBe(0);

    show(MANY + 1);

    expect(belowTheFold(log())).toBe(0);

    await expect.element(newest).not.toBeInTheDocument();
  });

  it.each(HEIGHTS)('are whole, at the newest and at the oldest, in a window %i high', async (high) => {
    expect.hasAssertions();

    await page.viewport(WIDE, high);
    talkOf().show(MANY);

    expect(cutIn(log())).toStrictEqual([]);

    log().scrollTop = 0;

    expect(cutIn(log())).toStrictEqual([]);
  });

  it('stay where they are read, until the button leads back', async () => {
    expect.hasAssertions();

    const { show } = talkOf();
    show(MANY);
    log().scrollTop = 0;

    await expect.element(newest).toBeVisible();

    show(MANY + 1);

    expect(log().scrollTop).toBe(0);

    await userEvent.click(newest);
    await vi.waitFor(() => {
      expect(belowTheFold(log())).toBe(0);
    });
  });
});

describe('a written line', () => {
  it.each(['', '   '])('that says nothing is not sent: "%s"', async (draft) => {
    expect.hasAssertions();

    const { say, show } = talkOf();
    show(1);
    await userEvent.fill(field, draft);
    await userEvent.click(send);
    await userEvent.type(field, '{Enter}');

    expect(say).not.toHaveBeenCalled();
  });

  it('is sent once without the space around it, and leaves the field empty', async () => {
    expect.hasAssertions();

    const { say, show } = talkOf();
    show(1);
    await userEvent.fill(field, ' ready ');
    await userEvent.type(field, '{Enter}');

    expect(say.mock.calls).toStrictEqual([['ready']]);

    await expect.element(field).toHaveValue('');
  });
});
