// The windows over the list of open games: who has the keys, and that all of them is reached on a phone.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { PIXEL, outside, shown } from '#catalogue/menu/shown-menu.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import captions from '#parts/components/data-display/game-captions/game-captions.module.css';
import detail from '#parts/widgets/details/game-detail/game-detail.module.css';
import host from '#parts/widgets/dialogs/host-window/host-window.module.css';
import { SCREENS } from '#testing/listed-screens.ts';

const PHONES = [
  { high: 844, input: 'touch', name: 'a phone', wide: 390 },
  { high: 390, input: 'touch', name: 'a phone held sideways', wide: 844 },
] as const;

const PC = { high: 1080, input: 'pointer', name: 'PC', wide: 1920 } as const;

/** Further than any window scrolls. */
const FAR = 10_000;

/** The least room between two words of a line. */
const APART = 4;

/** The pieces that a part draws under one of its own names. */
const named = (styles: Readonly<Record<string, string>>, name: string): string => `.${styles[name] ?? ''}`;

const boxOf = (place: HTMLElement, found: string): DOMRect => {
  const box = place.querySelector(found)?.getBoundingClientRect();
  if (box === undefined) {
    throw new Error(`${found} is not shown`);
  }
  return box;
};

const press = async (name: string): Promise<void> => {
  await userEvent.click(page.getByRole('button', { name }));
};

/** The pieces whose words are wider than their room. */
const cut = (place: HTMLElement, found: string): readonly string[] =>
  [...place.querySelectorAll(found)]
    .filter(({ clientWidth, scrollWidth }) => scrollWidth > clientWidth + PIXEL)
    .map(({ textContent }) => textContent);

/** Where the words of a cell stand, also those that lie outside it. An arrow beside them is no word. */
const wordsIn = (cell: Element): DOMRect => {
  const range = document.createRange();
  range.selectNodeContents(cell.querySelector(named(captions, 'word')) ?? cell);
  return range.getBoundingClientRect();
};

/** The cells of a line whose words come closer to those before them than to be told apart. The name takes the rest
 * of the line and is the only one that may be shortened, so it is not asked. */
const touching = (line: Element): readonly string[] => {
  const cells = [...line.children].filter(
    (cell) => !cell.matches(`${named(captions, 'name')}, ${named(captions, 'picture')}`) && wordsIn(cell).width > 0,
  );
  return cells
    .filter((cell, index) => index > 0 && wordsIn(cell).left - wordsIn(cells[index - 1] ?? cell).right < APART)
    .map(({ textContent }) => textContent);
};

const sidesOf = (place: HTMLElement): DOMRect => {
  const { left, width } = place.querySelector('dialog section')?.getBoundingClientRect() ?? new DOMRect();
  return new DOMRect(left, -FAR, width, FAR + FAR);
};

const chosen = async (place: HTMLElement, title: string): Promise<void> => {
  // The name stands a second time beside the list, over what is known of the game.
  await userEvent.click(page.getByRole('button', { name: new RegExp(`^${title}, `, 'u') }));

  await expect.poll(() => place.querySelector(named(detail, 'title'))?.textContent).toBe(title);
};

describe('the windows over the open games', () => {
  it('give the keys to the field of the password, and Enter tries what is written', async () => {
    expect.hasAssertions();

    const place = await shown(PC, 'games');
    await chosen(place, 'Our own circle');
    // A press on a closed game asks for its password at once.

    await expect.element(page.getByRole('textbox', { name: texts['games/password'] })).toHaveFocus();

    await userEvent.keyboard('wrong{Enter}');

    await expect.element(page.getByText(texts['menu-games/wrong-password'])).toBeVisible();
  });

  it.each(PHONES)('let the whole form of a new game be reached on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');
    await press(texts['menu/host-game']);
    const pieces = [...place.querySelectorAll('dialog :is(input, button:not([tabindex="-1"]), aside)')];

    expect(outside(pieces, sidesOf(place))).toStrictEqual([]);
    expect(boxOf(place, named(host, 'map')).top).toBeGreaterThanOrEqual(boxOf(place, named(host, 'form')).bottom);
  });

  it.each(PHONES)('keep the clearing of the filters inside on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');
    await press(texts['menu/filters']);

    expect(outside([...place.querySelectorAll('dialog footer button')], sidesOf(place))).toStrictEqual([]);
  });
});

describe('the words of the open games', () => {
  it.each(SCREENS)('are read whole on the buttons of the chosen one on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');
    await chosen(place, 'Our own circle');

    expect(cut(place, `${named(detail, 'join')} *`)).toStrictEqual([]);
  });

  it.each(SCREENS)('stand apart from the words beside them on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, 'games');
    const lines = [...place.querySelectorAll(named(captions, 'frame'))];

    expect(lines.length).toBeGreaterThan(1);
    expect(lines.flatMap((line) => touching(line))).toStrictEqual([]);
  });
});
