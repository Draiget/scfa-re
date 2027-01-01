// The style sheet of the tokens: one block for what stands always, and one for each answer to a choice.
import { asRecord } from '#checks/record.ts';
import { extensionOf } from '#checks/source/definitions.ts';
import type { Choice } from '#checks/source/definitions.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { combinationsOf } from '#checks/source/values.ts';
import { blocksInCss } from './terrazzo.ts';
import type { Block } from './terrazzo.ts';

/** What the device has to be, in the words of CSS. */
const mediaOf = (condition: unknown): string => {
  const { 'asked-for': asked, 'narrower-than': width, 'points-with': pointer } = asRecord(condition);
  if (width !== undefined) {
    return `(width < ${String(asRecord(width)['value'])}px)`;
  }
  if (pointer === 'finger') {
    return '(pointer: coarse)';
  }
  if (asked === 'less-motion') {
    return '(prefers-reduced-motion: reduce)';
  }
  throw new Error(`${JSON.stringify(condition)}: has no words in CSS`);
};

const widthOf = (condition: unknown): number => Number(asRecord(asRecord(condition)['narrower-than'])['value'] ?? 0);

/** The narrower one comes later, so that it has the last word where both hold. */
const narrowLast = (one: readonly [string, unknown], other: readonly [string, unknown]): number =>
  widthOf(other[1]) - widthOf(one[1]);

const blocksOf = (choice: Choice, names: readonly string[]): readonly Block[] => {
  const { answers, id, takenWhen } = choice;
  const chosen = answers.map((answer, index): Block => {
    const selector = `[data-${id}="${answer}"]`;
    return { input: { [id]: answer }, names, selector: index === 0 ? `:root, ${selector}` : selector };
  });
  const taken = Object.entries(takenWhen)
    .toSorted(narrowLast)
    .map(
      ([answer, condition]): Block => ({
        input: { [id]: answer },
        media: mediaOf(condition),
        names,
        selector: `:root:not([data-${id}])`,
      }),
    );
  return [...chosen, ...taken];
};

/** What the device keeps free at each side. A page that shows another device writes its own values there. */
const insetsOf = ({ definitions }: CheckedSource): string => {
  const { sides, unit, 'when-unknown': unknown } = asRecord(extensionOf(definitions.entry.value)['insets']);
  const lines = (Array.isArray(sides) ? sides : []).map(
    (side) => `  --inset-${String(side)}: env(safe-area-inset-${String(side)}, ${String(unknown)}${String(unit)});\n`,
  );
  return `:root {\n${lines.join('')}}\n`;
};

/**
 * A variable is worked out where it stands, and what is below takes the result. A part that is given an answer of its own,
 * As a line of the chat is given the colour of its player, works out again what is made from that answer.
 */
const madeFrom = ({ id }: Choice, { definitions, values }: CheckedSource): readonly Block[] => {
  const own = new Set(definitions.all.filter(({ choice }) => choice === id).map(({ name }) => name));
  const names = [...new Set(definitions.all.map(({ name }) => name))].filter((name) => {
    const deps = values.choicesOf(name);
    return !own.has(name) && deps.length === 1 && deps[0]?.id === id;
  });
  return names.length === 0 ? [] : [{ input: {}, names, selector: `[data-${id}]` }];
};

/**
 * Every way the answers of one combination can stand on an element and its ancestors, each group of
 * answers on one element, in every order: the same element, or one below another, or the other way round.
 * A choice may stand on any ancestor, so a combination is only found when all of these are written.
 */
/** Beyond three standing together there is one way of standing to write: all of them on one element. */
const NESTED_LIMIT = 3;

/** Whether the place at `index` stands in a mask counted from one. */
const hasBit = (mask: number, index: number): boolean => Math.floor(mask / 2 ** index) % 2 === 1;

const selectorsOf = (parts: readonly string[]): readonly string[] => {
  if (parts.length === 0) {
    return [':root'];
  }
  if (parts.length > NESTED_LIMIT) {
    return [parts.join('')];
  }
  const results: string[] = [];
  const extend = (rest: readonly string[], chain: readonly string[]): void => {
    if (rest.length === 0) {
      results.push(chain.join(' '));
      return;
    }
    for (let mask = 1; mask < 2 ** rest.length; mask += 1) {
      const group = rest.filter((_, index) => hasBit(mask, index));
      const remaining = rest.filter((_, index) => !hasBit(mask, index));
      extend(remaining, [...chain, group.join('')]);
    }
  };
  extend(parts, []);
  return results;
};

/**
 * A token that hangs on more than one choice at once takes one block for each combination of answers, after the
 * blocks of one choice, so that the combination has the last word. An answer that is first needs no attribute.
 * Each combination is written for every way its answers can stand nested, so that the value is the same
 * whether the choices stand on one element or on ancestors of it.
 */
const combined = ({ definitions, values }: CheckedSource): readonly Block[] => {
  const groups = new Map<string, { readonly choices: readonly Choice[]; readonly names: string[] }>();
  for (const { name } of definitions.all) {
    const choices = values.choicesOf(name);
    if (choices.length > 1) {
      const key = choices.map(({ id }) => id).join(' ');
      const group = groups.get(key) ?? { choices, names: [] };
      if (!group.names.includes(name)) {
        group.names.push(name);
      }
      groups.set(key, group);
    }
  }
  const blocks: Block[] = [];
  for (const { choices, names } of groups.values()) {
    const first = new Map(choices.map(({ answers, id }) => [id, answers[0] ?? '']));
    const combos = combinationsOf(choices)
      .flatMap((input) => {
        const parts = choices.flatMap(({ id }) => {
          const answer = input[id];
          return answer === undefined || answer === first.get(id) ? [] : [`[data-${id}="${answer}"]`];
        });
        return selectorsOf(parts).map((selector) => ({ count: parts.length, input, selector }));
      })
      .toSorted((one, other) => one.count - other.count);
    for (const { input, selector } of combos) {
      blocks.push({ input, names, selector });
    }
  }
  return blocks;
};

const tokenSheet = async (source: CheckedSource): Promise<string> => {
  const { all, choices } = source.definitions;
  const namesOf = (id?: string): readonly string[] => [
    ...new Set(all.filter(({ choice }) => choice === id).map(({ name }) => name)),
  ];
  const always: Block = { input: {}, names: namesOf(), selector: ':root' };
  const blocks = [
    always,
    ...choices.flatMap((choice) => [...blocksOf(choice, namesOf(choice.id)), ...madeFrom(choice, source)]),
    ...combined(source),
  ];
  return `${await blocksInCss(source, blocks)}\n${insetsOf(source)}`;
};

export { tokenSheet };
