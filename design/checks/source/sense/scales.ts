// Gate 4, scales: values that have an order rise in it, for every answer to every choice that they depend on.
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord } from '#checks/record.ts';
import type { Definitions } from '#checks/source/definitions.ts';
import { refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';
import { choicesOfAll, combinationsOf } from '#checks/source/values.ts';
import type { Values } from '#checks/source/values.ts';

interface Step {
  readonly lower: string;
  readonly higher: string;
  readonly keys: readonly string[];
}

const stepsIn = (scale: unknown, index: number): readonly Step[] => {
  const names = asList(scale).map(String);
  return names.slice(1).map((higher, step) => ({
    higher,
    keys: ['scales', String(index), String(step + 1)],
    lower: names[step] ?? '',
  }));
};

const stepsOf = (document: Document): readonly Step[] =>
  asList(asRecord(document.value)['scales']).flatMap((scale, index) => stepsIn(scale, index));

/** With the other names, so that one that is wrong in two places is told of both. */
const checkScaleNames = (document: Document, { all }: Definitions): readonly Finding[] => {
  const known = new Set(all.map(({ name }) => name));
  return stepsOf(document)
    .filter(({ higher, lower }) => !known.has(lower) || !known.has(higher))
    .map(({ keys }) => refuse({ allowed: 'names of tokens that are there', document, keys }));
};

const checkScales = (document: Document, values: Values): readonly Finding[] => {
  const numberOf = (name: string, answers: Readonly<Record<string, string>>): number => {
    const value = values.valueOf(name, answers);
    return value.kind === 'number' ? value.number : Number.NaN;
  };
  return stepsOf(document).flatMap(({ higher, keys, lower }) => {
    const wrong = combinationsOf(choicesOfAll(values, [lower, higher])).find(
      (answers) => !(numberOf(lower, answers) < numberOf(higher, answers)),
    );
    return wrong === undefined
      ? []
      : [refuse({ allowed: `more than ${lower}, also with ${JSON.stringify(wrong)}`, document, keys })];
  });
};

export { checkScaleNames, checkScales };
