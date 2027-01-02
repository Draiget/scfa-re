// The details of the unit restrictions: for every unit and kind all words stand inside the box, and nothing moves while the
// Pointer goes over them.
import { act } from 'preact/test-utils';
import { describe, expect, it } from 'vitest';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { CATALOGUE_DEMO } from './demo-units.ts';
import { roomOn } from './shown-room.ts';

const TITLE = texts['rules/unit-restrictions'];
const PAGE = `section[aria-label="${TITLE}"]`;
/** From this width on the page has a column for the details. */
const WITH_DETAILS = 1400;
/** Every size of the column and of its words: above this width and height nothing of them changes. */
const LARGEST = { high: 1080, wide: 1920 };
const LISTED = SCREENS.filter(({ high, wide }) => wide >= WITH_DETAILS && wide <= LARGEST.wide && high <= LARGEST.high);

const allOf = (selector: string): readonly HTMLElement[] => [
  ...document.querySelectorAll<HTMLElement>(`${PAGE} ${selector}`),
];

const box = (): HTMLElement => {
  const found = allOf('aside > :last-child').at(-1);
  if (found === undefined) {
    throw new TypeError('the page has no box for the details');
  }
  return found;
};

/** The words that reach past the inner edge of the box, which is as far from its border on every side. */
const cutIn = (frame: HTMLElement): readonly string[] => {
  const edge = frame.getBoundingClientRect();
  const inset = (frame.firstElementChild?.getBoundingClientRect().top ?? edge.top) - edge.top;
  const bottom = edge.bottom - inset;
  const right = edge.right - inset;
  return [...frame.querySelectorAll('*')].flatMap((part) => {
    const at = part.getBoundingClientRect();
    return at.bottom > bottom || at.right > right ? [part.textContent] : [];
  });
};

/** Points at every unit and every kind, one after the other, and keeps what this sees of each. */
const pointAtAll = async <Seen,>(see: () => Seen): Promise<readonly Seen[]> =>
  await Array.fromAsync(allOf(':is([data-unit], [data-preset])'), async (pointed) => {
    await act(() => {
      pointed.dispatchEvent(new MouseEvent('mouseover', { bubbles: true }));
    });
    return see();
  });

const openOn = async (screen: (typeof SCREENS)[number]): Promise<void> => {
  await Promise.all([...document.fonts].map(async (face) => await face.load()));
  const show = await roomOn(screen);
  show();
  await act(() => {
    document.querySelector<HTMLElement>(`button[aria-label^="${TITLE}"]`)?.click();
  });

  await expect.poll(() => allOf('[data-unit]').length).toBe(CATALOGUE_DEMO.units.length);
};

/** Bans every kind, so that what bans a unit is as long as it can be. */
const banAll = async (): Promise<void> => {
  await Array.fromAsync(allOf(`[data-preset][aria-pressed="false"]`), async ({ dataset }) => {
    await act(() => {
      const [kind] = allOf(`[data-preset="${dataset['preset'] ?? ''}"]`);
      if (kind?.ariaPressed === 'false') {
        kind.click();
      }
    });
  });
};

describe('the details of the unit restrictions', () => {
  it.each(LISTED)('show every unit and kind whole on $name, and the box stays where it is', async (screen) => {
    expect.hasAssertions();

    await openOn(screen);
    const before = box().getBoundingClientRect().top;
    const seen = await pointAtAll(() => ({ cut: cutIn(box()), top: box().getBoundingClientRect().top }));

    expect(seen.flatMap(({ cut }) => cut)).toStrictEqual([]);
    expect([...new Set(seen.map(({ top }) => top))]).toStrictEqual([before]);
  });

  it.each(LISTED)('show every unit and kind whole on $name when every kind is banned', async (screen) => {
    expect.hasAssertions();

    await openOn(screen);
    const { bottom } = box().getBoundingClientRect();
    await banAll();
    const cut = await pointAtAll(() => cutIn(box()));

    expect(cut.flat()).toStrictEqual([]);
    expect(box().getBoundingClientRect().bottom).toBe(bottom);
  });
});
