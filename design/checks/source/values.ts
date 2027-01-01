// What a token is in the end, for one answer to each choice: plain numbers, colours and names, without a word of any
// Platform. Both generators and the gate of sense take their values from here.
import { asList, asRecord } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';
import { isReference, nameIn } from './definitions.ts';
import type { Choice, Definition, Definitions } from './definitions.ts';

/** Red, green, blue and how much can be seen, each from 0 to 1. */
type Colour = readonly [number, number, number, number];

interface Shadow {
  readonly colour: Colour;
  readonly across: number;
  readonly down: number;
  readonly blur: number;
  readonly spread: number;
  readonly inside: boolean;
}

/** A length is in the design's pixels, a time in milliseconds. */
type Value =
  | { readonly kind: 'colour'; readonly colour: Colour }
  | { readonly kind: 'number'; readonly number: number }
  | { readonly kind: 'numbers'; readonly numbers: readonly number[] }
  | { readonly kind: 'names'; readonly names: readonly string[] }
  | { readonly kind: 'shadows'; readonly shadows: readonly Shadow[] };

type Answers = Readonly<Record<string, string>>;

interface Values {
  /** The choices that a token depends on, in the order of the entry. */
  readonly choicesOf: (name: string) => readonly Choice[];
  readonly valueOf: (name: string, answers: Answers) => Value;
}

const PLACES = 10_000;

/** Where a colour says how much of it can be seen. */
const SEEN = 3;

/** Four places are finer than any screen shows, and the same on every machine. */
const rounded = (number: number): number => Math.round(number * PLACES) / PLACES;

const numberIn = (value: unknown): number => Number(asRecord(value)['value'] ?? value);

/** How a second colour is laid into a first one, each weighed by how much of it can be seen. */
const mixed = (first: Colour, second: Colour, share: number): Colour => {
  const seenFirst = first[SEEN];
  const seenSecond = second[SEEN];
  const seen = seenFirst * (1 - share) + seenSecond * share;
  const part = (index: 0 | 1 | 2): number =>
    seen === 0 ? 0 : (first[index] * seenFirst * (1 - share) + second[index] * seenSecond * share) / seen;
  return [rounded(part(0)), rounded(part(1)), rounded(part(2)), rounded(seen)];
};

const colourIn = (value: UnknownRecord): Colour => {
  const [red, green, blue] = asList(value['components']).map(Number);
  return [red ?? 0, green ?? 0, blue ?? 0, Number(value['alpha'] ?? 1)];
};

const shadowIn = (given: unknown, colourOf: (value: unknown) => Colour): Shadow => {
  const shadow = asRecord(given);
  return {
    across: numberIn(shadow['offsetX']),
    blur: numberIn(shadow['blur']),
    colour: colourOf(shadow['color']),
    down: numberIn(shadow['offsetY']),
    inside: shadow['inset'] === true,
    spread: numberIn(shadow['spread']),
  };
};

const referencesOf = ({ made, value }: Definition): readonly string[] =>
  [value, asRecord(made['mix'])['with'], ...asList(value).map((one) => asRecord(one)['color'])]
    .filter((one) => isReference(one))
    .map((one) => nameIn(one));

const isTaken = ({ answer, choice }: Definition, answers: Answers, first: ReadonlyMap<string, string>): boolean =>
  choice === undefined || (answers[choice] ?? first.get(choice)) === answer;

const valuesOf = ({ all, choices }: Definitions): Values => {
  const byName = Map.groupBy(all, ({ name }) => name);
  const first = new Map(choices.map(({ answers, id }) => [id, answers[0] ?? '']));

  /** The choices a name hangs on in this source: worked out once per name, for they change nothing while it stands. */
  const idsByName = new Map<string, readonly (string | undefined)[]>();

  const idsOf = (name: string): readonly (string | undefined)[] => {
    const known = idsByName.get(name);
    if (known !== undefined) {
      return known;
    }
    const ids = (byName.get(name) ?? []).flatMap((one) => [
      one.choice,
      ...referencesOf(one).flatMap((other) => idsOf(other)),
    ]);
    idsByName.set(name, ids);
    return ids;
  };

  const definitionOf = (name: string, answers: Answers): Definition => {
    const definition = byName.get(name)?.findLast((one) => isTaken(one, answers, first));
    if (definition === undefined) {
      throw new Error(`${name}: has no value for ${JSON.stringify(answers)}`);
    }
    return definition;
  };

  const colourOf = (given: unknown, answers: Answers): Colour => {
    if (!isReference(given)) {
      return colourIn(asRecord(given));
    }
    const { made, value } = definitionOf(nameIn(given), answers);
    const colour = colourOf(value, answers);
    const mix = asRecord(made['mix']);
    if (isReference(mix['with'])) {
      return mixed(colour, colourOf(mix['with'], answers), Number(mix['share']));
    }
    const [red, green, blue, seen] = colour;
    return [red, green, blue, rounded(seen * Number(made['opacity'] ?? 1))];
  };

  const valueOf = (name: string, answers: Answers): Value => {
    const { type, value } = definitionOf(name, answers);
    if (type === 'color') {
      return { colour: colourOf(`{${name}}`, answers), kind: 'colour' };
    }
    if (isReference(value)) {
      return valueOf(nameIn(value), answers);
    }
    if (type === 'shadow') {
      const shadows = asList(value).map((one) => shadowIn(one, (colour) => colourOf(colour, answers)));
      return { kind: 'shadows', shadows };
    }
    if (type === 'fontFamily') {
      return { kind: 'names', names: asList(value).map(String) };
    }
    return type === 'cubicBezier'
      ? { kind: 'numbers', numbers: asList(value).map(Number) }
      : { kind: 'number', number: numberIn(value) };
  };

  return {
    choicesOf: (name): readonly Choice[] => {
      const ids = new Set(idsOf(name));
      return choices.filter(({ id }) => ids.has(id));
    },
    valueOf,
  };
};

/** Every combination of one answer to each of the choices. */
const combinationsOf = (choices: readonly Choice[]): readonly Answers[] => {
  let found: readonly Answers[] = [{}];
  for (const { answers, id } of choices) {
    found = found.flatMap((before) => answers.map((answer) => ({ ...before, [id]: answer })));
  }
  return found;
};

/** The choices that at least one of the tokens depends on. */
const choicesOfAll = (values: Values, names: readonly string[]): readonly Choice[] => [
  ...new Set(names.flatMap((name) => values.choicesOf(name))),
];

export { choicesOfAll, combinationsOf, mixed, referencesOf, valuesOf };
export type { Answers, Colour, Shadow, Value, Values };
