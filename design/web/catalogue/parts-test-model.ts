// What the parts test takes from beside the source: the control a case means, and the given a flag is compared in.
// The parts that do nothing are named there.
import { middleOf } from '#parts/testing/middle.ts';
import { expect, vi } from 'vitest';
import { allFacts } from './part-facts.ts';
import type { Changes, NamedControl } from './sample.ts';

const roleOf = (element: Element): string =>
  element.getAttribute('role') ?? (element.tagName === 'BUTTON' ? 'button' : '');

/** The name a player hears for a control: its spoken name where it has one, else the words that stand on it. */
const spokenNameOf = (element: Element): string =>
  (element.getAttribute('aria-label') ?? element.textContent).replaceAll(/\s+/gu, ' ').trim();

const matchesNamedControl = (element: Element, named: NamedControl): boolean =>
  roleOf(element) === named.role && spokenNameOf(element) === named.name;

/** The one control of the part that the sample names. Without a name, the part itself is that control. */
const meantControlOf = (part: HTMLElement, named: NamedControl | undefined): HTMLElement => {
  if (named === undefined) {
    return part;
  }
  const found = [part, ...part.querySelectorAll('*')].filter(
    (element): element is HTMLElement => element instanceof HTMLElement && matchesNamedControl(element, named),
  );
  const [only] = found;
  if (only === undefined || found.length !== 1) {
    throw new Error(
      `the sample names one control "${named.name}" by role "${named.role}", and the part shows ${found.length}`,
    );
  }
  return only;
};

/** The element that a pointer at the middle of the control reaches, where it reaches the control itself and not a
 * covering thing or a frame still closing. */
const elementAtTheMiddleOf = (control: HTMLElement): Element | undefined => {
  const { height, width } = control.getBoundingClientRect();
  if (width === 0 || height === 0) {
    return undefined;
  }
  const { x, y } = middleOf(control);
  const hit = document.elementFromPoint(x, y);
  return hit !== null && (hit === control || control.contains(hit)) ? hit : undefined;
};

/** A control that opens from a frame is first asserted hittable: waited for is the condition, not a time. */
const assertHittable = async (control: HTMLElement): Promise<void> => {
  // A bar is wider than the window of the tests: a person would move the page to its end, too.
  control.scrollIntoView({ block: 'nearest', inline: 'nearest' });
  await vi.waitFor(() => {
    expect(elementAtTheMiddleOf(control)).toBeDefined();
  });
};

/** The same assertion, where the case reaches the control by a pointer at all. A disabled control is not pressed
 * at all, so nothing is asserted of where a pointer would land on it. */
const assertHittableWhenPointed = async (control: HTMLElement, by: string): Promise<void> => {
  if ((by === 'mouse' || by === 'finger') && !control.matches(':disabled')) {
    await assertHittable(control);
  }
};

/** What a flag is compared in, where its place is one form of the part: `own` stands only in the grid, and
 * `signed` speaks only without a rating, and `listed` only where no column says it already, and `rated` stands only in the facts
 * that a guest reads, as the parts themselves say. */
const FLAG_GIVEN: Readonly<Record<string, Readonly<Record<string, Changes>>>> = {
  'components/data-display/map-card': {
    whole: { name: 'A long name of a map that breaks into more than one line in its tile' },
  },
  'components/selection/dress-picker': { own: { kind: 'grid' } },
  'screens/scenes/restrictions-page': { listed: { form: 'small' } },
  'widgets/bars/menu-bar': { signed: { rating: undefined } },
  'widgets/dialogs/about-room': { rated: { guest: true } },
  'widgets/dialogs/player-window': { measuring: { mine: true } },
};

const withFlagGiven = (path: string, id: string, changes: Changes): Changes => ({
  ...FLAG_GIVEN[path]?.[id],
  ...changes,
});

/** The parts that answer neither a mouse, a finger nor a key: no state, no case of input and nothing asked for.
 * Named here, so that a part which stops answering is seen, and a new part that does nothing is named too. */
const DOING_NOTHING = [
  'components/data-display/chat-line',
  'components/data-display/fact-row',
  'components/data-display/map-sketch',
  'components/data-display/place-diamond',
  'components/input/field',
  'components/input/form-row',
  'components/status/count',
  'components/status/game-tags',
  'components/status/sim-speed',
  'components/status/progress-bar',
  'components/status/tag',
  'primitives/graphics/avatar',
  'primitives/graphics/faction-sign',
  'primitives/graphics/flag',
  'primitives/graphics/icon',
  'primitives/grids/player-columns',
  'primitives/surfaces/head-line',
  'primitives/surfaces/panel',
  'primitives/surfaces/plating',
  'widgets/details/ban-detail',
] as const;

/** The parts that answer neither a mouse, a finger nor a key, made from what the source says of each part. */
const partsThatDoNothing = (): readonly string[] =>
  allFacts
    .filter(
      ([, { events, input, states }]) => events.length === 0 && Object.keys(input).length === 0 && states.length === 0,
    )
    .map(([part]) => part);

export {
  assertHittableWhenPointed,
  DOING_NOTHING,
  matchesNamedControl,
  meantControlOf,
  partsThatDoNothing,
  spokenNameOf,
  withFlagGiven,
};
