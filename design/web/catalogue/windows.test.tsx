// Every window of the source is left in the same way: by the cross of its title, by Escape and by the button that closes
// It, which all ask for one and the same thing.
import { userEvent } from 'vitest/browser';
import { render } from 'preact';
import { describe, expect, it, onTestFinished } from 'vitest';
import { act } from 'preact/test-utils';
import { factsOf } from './part-facts.ts';
import { listenTo } from './parts-test-model.ts';
import { sampleOf, showPart } from './shown-part.ts';

const WINDOW = 'components/overlays/window';

const sources = import.meta.glob<{ readonly 'made-of'?: readonly string[] }>('../../source/*/*/*/*.json', {
  eager: true,
  import: 'default',
});

const windows = [
  WINDOW,
  ...Object.entries(sources)
    .filter(([, source]) => (source['made-of'] ?? []).includes(WINDOW))
    .map(([path]) => path.replaceAll(/^\.\.\/\.\.\/source\/|\/[^/]+\.json$/gu, '')),
];

/** Each window as it stands first and in each of its scenes, but where it is closing already. */
const cases = windows.flatMap((part) =>
  [
    ['as given', {}] as const,
    ...Object.entries(sampleOf(part).scenes ?? {}).map(([name, { given }]) => [name, given] as const),
  ]
    .filter(([, given]) => !('leaving' in given))
    .map(([scene, given]) => ({ given, part, scene })),
);

const drawn = import.meta.glob<string>('../*/*/*/*.tsx', { eager: true, import: 'default', query: '?raw' });

/** The windows whose foot has a button that closes them. One that only shows or picks is left by its cross alone. */
const closedFromFoot = new Set([
  WINDOW,
  ...Object.entries(drawn)
    .filter(([, text]) => text.includes(' cancel={'))
    .map(([path]) => path.replaceAll(/^\.\.\/|\/[^/]+\.tsx$/gu, '')),
]);

const asking = cases.filter(({ given, part }) => closedFromFoot.has(part) && !('cancel' in given));

interface Shown {
  readonly given: Readonly<Record<string, unknown>>;
  readonly part: string;
}

const show = async ({ given, part }: Shown): Promise<readonly string[]> => {
  const { asked, listening } = listenTo(factsOf(part));
  const place = document.createElement('div');
  document.body.append(place);
  onTestFinished(() => {
    render(undefined, place);
    place.remove();
  });
  await act(() => {
    render(showPart(part, { ...given, ...listening }), place);
  });
  return asked;
};

const press = (buttons: string): void => {
  document.querySelector<HTMLButtonElement>(buttons)?.click();
};

describe('the ways out of a window', () => {
  it.each(cases)('$part, $scene: the cross and Escape ask for the same', async (shown) => {
    expect.hasAssertions();

    const asked = await show(shown);
    press('header button');
    await userEvent.keyboard('{Escape}');

    expect(asked).toHaveLength(2);
    expect(new Set(asked).size).toBe(1);
  });

  it.each(asking)('$part, $scene: the cross and the first button of the foot ask for the same', async (shown) => {
    expect.hasAssertions();

    const asked = await show(shown);
    press('header button');
    press('footer button');

    expect(asked).toHaveLength(2);
    expect(new Set(asked).size).toBe(1);
  });

  it('by Escape is only the one of the window on top, and not of one that is closing', async () => {
    expect.hasAssertions();

    const below = await show({ given: {}, part: WINDOW });
    const top = await show({ given: {}, part: WINDOW });
    const closing = await show({ given: { leaving: true }, part: WINDOW });
    await userEvent.keyboard('{Escape}');

    expect({ below, closing, top }).toStrictEqual({ below: [], closing: [], top: ['onClose'] });
  });
});
