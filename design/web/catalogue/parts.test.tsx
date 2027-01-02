// What holds for every part, made from its file in the source: each answer and each state can be seen, each case of input
// Asks for what it says, and each thing that can be pressed has a name.
import { takeColoursOfPlayer } from '#parts/testing/colours.ts';
import { doSteps, letGoOfAll } from '#parts/testing/input-steps.ts';
import { lookOf } from '#parts/testing/look.ts';
import { h, render } from 'preact';
import type { VNode } from 'preact';
import { describe, expect, it, vi } from 'vitest';
import {
  DOING_NOTHING,
  assertHittableWhenPointed,
  meantControlOf,
  partsThatDoNothing,
  spokenNameOf,
  withFlagGiven,
} from './parts-test-model.ts';
import { expectEachButtonAsksForOneThing, listenTo } from './buttons-asked.ts';
import { allFacts } from './part-facts.ts';
import type { PartFacts } from './part-facts.ts';
import type { Changes, NamedControl, SuppliedControl } from './sample.ts';
import { sampleOf, samplePaths, showPart } from './shown-part.ts';
import { REACHED, isOnlySaid, isReached } from './states-reached.ts';

const placed = (shown: VNode): HTMLElement => {
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  render(shown, place);
  const part = place.firstElementChild;
  if (!(part instanceof HTMLElement)) {
    throw new TypeError('the sample shows nothing');
  }
  return part;
};

/** How a part is shown, with what its sample adds. */
interface ShownPart {
  readonly control: NamedControl | undefined;
  readonly scenes: readonly ((changes: Changes) => VNode)[];
  readonly show: (changes: Changes) => VNode;
  readonly supplied: readonly SuppliedControl[];
}

const sampleOfPart = (path: string): ShownPart => ({
  control: sampleOf(path).control,
  scenes: Object.values(sampleOf(path).scenes ?? {}).map(
    ({ given }) =>
      (changes: Changes) =>
        showPart(path, { ...given, ...changes }),
  ),
  show: (changes) => showPart(path, changes),
  supplied: sampleOf(path).supplied ?? [],
});

/** The part as it is given, and with each answer to each choice that changes all of it. */
const formsOf = ({ answers, choices }: PartFacts): readonly (readonly [string, Changes])[] => [
  ['as given', {}],
  ...choices.flatMap((id) =>
    (answers[id] ?? []).map((answer): readonly [string, Changes] => [`${id} ${answer}`, { [id]: answer }]),
  ),
];

const lookWith = (sample: ShownPart, changes: Changes): string => lookOf(placed(sample.show(changes)));

/** The part as it is given, with each answer and each flag turned, and its further cases. */
const everythingOf = ({ scenes, show }: ShownPart, changes: Changes, facts: PartFacts): readonly VNode[] => [
  show(changes),
  ...Object.entries(facts.answers).flatMap(([id, answers]) =>
    answers.map((answer) => show({ ...changes, [id]: answer })),
  ),
  ...Object.entries(facts.flags).map(([id, first]) => show({ ...changes, [id]: !first })),
  ...scenes.map((scene) => scene(changes)),
];

/** What can be pressed in the whole sample, one button after the other. */
const buttonsIn = (shown: VNode): readonly HTMLButtonElement[] => [
  ...(placed(shown).parentElement?.querySelectorAll('button') ?? []),
];

describe('samples', () => {
  it('are of parts that the source has', () => {
    const known = new Set(allFacts.map(([part]) => part));

    expect(samplePaths.filter((path) => !known.has(path))).toStrictEqual([]);
  });

  it('the parts that do nothing are the ones named', () => {
    expect(partsThatDoNothing().toSorted()).toStrictEqual([...DOING_NOTHING].toSorted());
  });
});

describe.each(allFacts)('%s', (path, facts) => {
  const sample = sampleOfPart(path);

  it.each(Object.entries(facts.answers))('each answer to %s looks different', async (id, answers) => {
    expect.hasAssertions();

    await letGoOfAll();
    const looks = answers.map((answer) => lookWith(sample, { [id]: answer }));

    expect(new Set(looks).size).toBe(answers.length);
  });

  it.each(Object.entries(facts.flags))('%s can be seen', async (id, first) => {
    expect.hasAssertions();

    await letGoOfAll();

    expect(lookWith(sample, withFlagGiven(path, id, { [id]: !first }))).not.toBe(
      lookWith(sample, withFlagGiven(path, id, { [id]: first })),
    );
  });

  it.each(Object.entries(facts.flags))('%s is not turned in the part as it is given', async (id, first) => {
    expect.hasAssertions();

    await letGoOfAll();

    expect(lookWith(sample, withFlagGiven(path, id, {}))).toBe(
      lookWith(sample, withFlagGiven(path, id, { [id]: first })),
    );
  });

  it('everything in it that can be pressed has a name', () => {
    const names = everythingOf(sample, {}, facts).flatMap((one) =>
      buttonsIn(one).map((button) => spokenNameOf(button)),
    );

    expect(names).not.toContain('');
  });

  it('asks for one thing by each button, and in its cases for each of its events', async () => {
    expect.hasAssertions();

    const { asked, listening } = listenTo(facts);
    const buttons = buttonsIn(h('div', {}, everythingOf(sample, listening, facts)));
    await expectEachButtonAsksForOneThing({ asked, buttons, events: facts.events, supplied: sample.supplied });

    expect([...new Set(asked)].toSorted()).toStrictEqual(facts.events.toSorted());
  });
});

describe.each(allFacts.filter(([, facts]) => isOnlySaid(facts)))('what is in force in %s', (path, facts) => {
  const sample = sampleOfPart(path);

  it('stands out in the part as it is given, or in one of its cases', async () => {
    expect.hasAssertions();

    await letGoOfAll();
    const all = placed(h('div', {}, everythingOf(sample, {}, facts)));
    const lit = [...all.querySelectorAll<HTMLElement>('[data-lit]')];
    const plain = lit.map((one) => {
      const before = lookOf(one);
      delete one.dataset['lit'];
      return lookOf(one) === before;
    });

    expect(lit.length).toBeGreaterThan(0);
    expect(plain).not.toContain(true);
  });
});

describe.each(allFacts.filter(([, facts]) => isReached(facts)))('the states of %s', (path, facts) => {
  const sample = sampleOfPart(path);

  describe.each(formsOf(facts))('%s', (_form, form) => {
    it.each(Object.entries(REACHED).filter(([, { state }]) => facts.states.includes(state)))(
      '%s can be seen',
      async (_state, { by, does }) => {
        expect.hasAssertions();

        await letGoOfAll();
        const part = placed(sample.show(form));
        const control = meantControlOf(part, sample.control);
        await assertHittableWhenPointed(control, by);
        const atRest = lookOf(part);
        await doSteps({ by, control, part, steps: does });
        await vi.waitFor(() => {
          expect(lookOf(part)).not.toBe(atRest);
        });
      },
    );
  });
});

describe.each(allFacts.filter(([, { states }]) => states.includes('focus')))('the focus colours of %s', (path) => {
  const sample = sampleOfPart(path);

  it('show the focus in the colours of a player too', async () => {
    expect.hasAssertions();

    await letGoOfAll();
    await takeColoursOfPlayer(true);
    const part = placed(sample.show({}));
    const control = meantControlOf(part, sample.control);
    await doSteps({ by: 'keyboard', control, part, steps: ['focus'] });
    const { outlineColor, outlineStyle } = getComputedStyle(control);
    await takeColoursOfPlayer(false);

    expect(outlineStyle).toBe('solid');
    expect(outlineColor).not.toBe('rgba(0, 0, 0, 0)');
  });
});

describe.each(allFacts.filter(([, { input }]) => Object.keys(input).length > 0))('the input of %s', (path, facts) => {
  const sample = sampleOfPart(path);

  it.each(Object.entries(facts.input))('%s', async (_name, one) => {
    expect.hasAssertions();

    const { asked, listening } = listenTo(facts);
    const turned = vi.fn<() => void>();
    await letGoOfAll();
    const part = placed(sample.show({ ...one.given, ...listening }));
    const control = meantControlOf(part, sample.control);
    await assertHittableWhenPointed(control, one.input);
    part.parentElement?.addEventListener('wheel', turned);
    await doSteps({ by: one.input, control, part, steps: one.does });
    await vi.waitFor(() => {
      expect(turned).toHaveBeenCalledTimes(Number(one['passes-on']));
      expect(asked).toStrictEqual(one.emits);
    });
  });
});
