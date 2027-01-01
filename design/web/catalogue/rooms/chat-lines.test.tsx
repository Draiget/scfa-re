// The talk of the preview on every screen: the whole conversation is seen, under its heading, and what came before it is
// Reached by wheel, finger and keys. What the player writes stands at its end.
import { describe, expect, it, onTestFinished } from 'vitest';
import { userEvent } from 'vitest/browser';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { PIXEL, boxOf, isWithin, seenOf } from '#testing/boxes.ts';
import { doSteps, letGoOfAll } from '#testing/input-steps.ts';
import { SCREENS, SCREEN_OF } from '#testing/listed-screens.ts';
import { roomOn } from './shown-room.ts';
import type { Show } from './shown-room.ts';

const VIEWERS = ['host', 'guest', 'observer'] as const;
/** The lines of the conversation itself, after those of who came in. */
const CONVERSATION = 6;
const LABEL = texts['players/chat'];
const SAID = 'I am writing this';
const MUCH = 12;
/** The screens on which the talk is turned: a computer, a laptop, a television, a tablet and a phone. */
const TURNED = ['1600x900, pointer', '1366x768, pointer', '1280x720, pointer', '1204x753, touch', '740x360, touch'];

const logIn = (room: Element): HTMLElement => {
  const log = room.querySelector<HTMLElement>('[role="log"]');
  if (log === null) {
    throw new TypeError('the room has no chat');
  }
  return log;
};

const messagesIn = (log: Element): readonly string[] =>
  [...log.querySelectorAll('p')].map(({ textContent }) => textContent);

const wholeIn = (log: Element): readonly string[] =>
  [...log.querySelectorAll('p')]
    .filter((message) => isWithin(boxOf(message), seenOf(message)))
    .map(({ textContent }) => textContent);

/** The headings that say what the talk is. */
const headingsIn = (room: Element): readonly Element[] =>
  [...room.querySelectorAll('h2')].filter((heading) => heading.textContent === LABEL && heading.checkVisibility());

const below = ({ clientHeight, scrollHeight, scrollTop }: HTMLElement): number =>
  scrollHeight - clientHeight - scrollTop;

const chatOf = (show: Show, viewer: (typeof VIEWERS)[number] = 'host'): HTMLElement =>
  logIn(show({ part: 'chat', viewer }));

const openOn = async (name: string): Promise<HTMLElement> => {
  const screen = SCREEN_OF.get(name);
  if (screen === undefined) {
    throw new TypeError(`there is no screen ${name}`);
  }
  onTestFinished(letGoOfAll);
  return chatOf(await roomOn(screen));
};

const fieldIn = (): HTMLElement => {
  const field = document.querySelector<HTMLElement>(`input[aria-label="${texts['players/write-to-room']}"]`);
  if (field === null) {
    throw new TypeError('the chat has no field');
  }
  return field;
};

/** Lines enough that no screen shows them all. */
const sayMuch = async (left = MUCH): Promise<void> => {
  if (left === 0) {
    return;
  }
  await userEvent.fill(fieldIn(), SAID);
  await userEvent.keyboard('{Enter}');
  await sayMuch(left - 1);
};

describe.each(SCREENS)('the talk on $name, $wide x $high', (glass) => {
  it.each(VIEWERS)('shows the conversation whole, its newest line last: %s', async (viewer) => {
    expect.hasAssertions();

    const show = await roomOn(glass);
    const log = chatOf(show, viewer);

    expect(below(log)).toBeLessThanOrEqual(PIXEL);
    expect(wholeIn(log).slice(-CONVERSATION)).toStrictEqual(messagesIn(log).slice(-CONVERSATION));
  });

  it('stands under its heading', async () => {
    expect.hasAssertions();

    const show = await roomOn(glass);
    const log = chatOf(show);
    const [heading] = headingsIn(document.body).map((found) => boxOf(found));

    expect(heading?.bottom).toBeLessThanOrEqual(boxOf(log).top + PIXEL);
    expect(heading?.left).toBeLessThan(boxOf(log).right);
  });
});

describe.each(TURNED)('the talk on %s', (name) => {
  it('goes back by a finger and on by a wheel', async () => {
    expect.hasAssertions();

    const log = await openOn(name);
    await sayMuch();
    const newest = log.scrollTop;
    await doSteps({ by: 'finger', part: log, steps: ['press', 'move-away', 'release'] });

    await expect.poll(() => log.scrollTop).toBeLessThan(newest);

    log.scrollTop = 0;
    await doSteps({ by: 'wheel', part: log, steps: ['turn-wheel'] });

    await expect.poll(() => log.scrollTop).toBeGreaterThan(0);
  });

  it('goes back and on by the keys, also while the player writes', async () => {
    expect.hasAssertions();

    const log = await openOn(name);
    await sayMuch();
    const newest = log.scrollTop;
    fieldIn().focus();
    await userEvent.keyboard('{PageUp}');

    await expect.poll(() => log.scrollTop).toBeLessThan(newest);

    await userEvent.keyboard('{PageDown}{PageDown}{ArrowDown}');

    await expect.poll(() => below(log)).toBeLessThanOrEqual(PIXEL);
  });

  it('has at its end what the player writes, in his name', async () => {
    expect.hasAssertions();

    const log = await openOn(name);
    const before = messagesIn(log);
    await userEvent.fill(fieldIn(), SAID);
    await userEvent.keyboard('{Enter}');

    await expect.poll(() => messagesIn(log)).toHaveLength(before.length + 1);

    expect(wholeIn(log).at(-1)).toContain(SAID);
    expect(below(log)).toBeLessThanOrEqual(PIXEL);
  });
});
