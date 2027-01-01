// What the source says about each part, in one form for all of them.
import { facts } from '#generated/facts.ts';

interface PropertyFacts {
  /** What it can be; empty for what no list of answers can say. */
  readonly answers: readonly string[];
  /** What stands when nothing is given; empty when the source names nothing. */
  readonly first: boolean | number | string;
  readonly isOptional: boolean;
  readonly name: string;
  /** A text by its name in the source, a number as it is written. */
  readonly samples: readonly string[];
  readonly says: string;
  readonly type: string;
}

interface InputCase {
  readonly does: readonly string[];
  readonly emits: readonly string[];
  readonly given: Readonly<Record<string, unknown>>;
  readonly input: 'finger' | 'keyboard' | 'mouse' | 'wheel';
  readonly 'passes-on': boolean;
}

type Words = Readonly<Record<string, string>>;

interface PartFacts {
  /** What can be chosen, by the name of the property. */
  readonly answers: Readonly<Record<string, readonly string[]>>;
  /** Which of them change the whole part, and not its sign alone. */
  readonly choices: readonly string[];
  readonly events: readonly string[];
  readonly 'events-say': Words;
  readonly flags: Readonly<Record<string, boolean>>;
  readonly group: string;
  readonly input: Readonly<Record<string, InputCase>>;
  readonly level: string;
  readonly properties: readonly PropertyFacts[];
  readonly rules: Readonly<Record<string, { readonly holds: string; readonly when: string }>>;
  readonly says: string;
  readonly states: readonly string[];
  readonly 'states-say': Words;
  readonly where: string;
}

const allFacts = Object.entries<PartFacts>(facts);

const factsOf = (path: string): PartFacts => {
  const found = allFacts.find(([one]) => one === path);
  if (found === undefined) {
    throw new Error(`the source has no part "${path}"`);
  }
  return found[1];
};

export { allFacts, factsOf };
export type { PartFacts, PropertyFacts };
