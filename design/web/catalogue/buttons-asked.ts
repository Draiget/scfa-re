// What the buttons of a part ask for: each one thing, and a button with a list of its own by each choice of that list.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { act } from 'preact/test-utils';
import { expect } from 'vitest';
import { matchesNamedControl, spokenNameOf } from './parts-test-model.ts';
import type { PartFacts } from './part-facts.ts';
import type { Changes, SuppliedControl } from './sample.ts';

/** A word in each field of what is shown, as an empty line is rightly never sent. */
const writeDrafts = async (): Promise<void> => {
  await act(() => {
    for (const field of document.body.querySelectorAll('input')) {
      field.value = texts['samples/chat-line'];
      field.dispatchEvent(new InputEvent('input', { bubbles: true }));
    }
  });
};

/** Each event of the part writes its name down. */
const listenTo = ({ events }: PartFacts): { readonly asked: readonly string[]; readonly listening: Changes } => {
  const asked: string[] = [];
  const pairs = events.map((event): readonly [string, () => void] => [
    event,
    (): void => {
      asked.push(event);
    },
  ]);
  return { asked, listening: Object.fromEntries(pairs) };
};

/** Each button asks for one thing: a part event, or the press of the supplied control that stands under its name.
 * What the drafts ask for is written down first and counted apart from the buttons. */
interface ButtonsAsked {
  readonly asked: readonly string[];
  readonly buttons: readonly HTMLButtonElement[];
  readonly events: readonly string[];
  readonly supplied: readonly SuppliedControl[];
}

/** Its press opens a list of its own, and only a choice of that list asks for something. */
const opensItsList = (button: HTMLButtonElement): boolean => button.getAttribute('aria-haspopup') === 'menu';

const openedList = async (button: HTMLButtonElement): Promise<readonly HTMLElement[]> => {
  if (button.getAttribute('aria-expanded') !== 'true') {
    await act(() => {
      button.click();
    });
  }
  return [...(button.parentElement?.querySelectorAll<HTMLElement>('[role="menuitemradio"]') ?? [])];
};

/** How often each choice of the list asks for something. A choice closes the list, so it is opened anew for each. */
const askedByChoices = async (button: HTMLButtonElement, asked: readonly string[]): Promise<readonly number[]> => {
  const choices = await openedList(button);
  return await Array.fromAsync(choices.keys(), async (place) => {
    const list = await openedList(button);
    const before = asked.length;
    await act(() => {
      list[place]?.click();
    });
    return asked.length - before;
  });
};

/** A list that stays shut, or a choice in it that asks for nothing or for two things, is named with its button. */
const expectEachChoiceAsksForOneThing = async (
  openers: readonly HTMLButtonElement[],
  asked: readonly string[],
): Promise<void> => {
  const counted = await Array.fromAsync(openers, async (button) => ({
    counts: await askedByChoices(button, asked),
    name: spokenNameOf(button),
  }));

  expect(counted.filter(({ counts }) => counts.length === 0 || counts.some((count) => count !== 1))).toStrictEqual([]);
};

const expectEachButtonAsksForOneThing = async ({ asked, buttons, events, supplied }: ButtonsAsked): Promise<void> => {
  for (const named of supplied) {
    expect(buttons.find((button) => matchesNamedControl(button, named))).toBeDefined();
  }
  await writeDrafts();
  const fromDrafts = [...asked];

  expect(fromDrafts.find((event) => !events.includes(event))).toBeUndefined();

  const answering = buttons.filter(({ disabled }) => !disabled);
  const openers = answering.filter((button) => opensItsList(button));
  await expectEachChoiceAsksForOneThing(openers, asked);

  for (const button of answering.filter((one) => !openers.includes(one))) {
    const askedBefore = asked.length;
    const heardBefore = supplied.map(({ heard }) => heard.length);
    button.click();
    const fired = supplied.filter(({ heard }, index) => heard.length > (heardBefore[index] ?? 0));
    const namedForButton = supplied.filter((named) => matchesNamedControl(button, named));

    expect({ button: spokenNameOf(button), count: asked.length - askedBefore + fired.length }).toStrictEqual({
      button: spokenNameOf(button),
      count: 1,
    });

    if (fired.length === 1) {
      expect(namedForButton).toStrictEqual(fired);
      expect(asked).toHaveLength(askedBefore);
    }
  }
};

export { expectEachButtonAsksForOneThing, listenTo };
