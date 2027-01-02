// Each value that the source names for a property of a part, as the part takes it: its answers, or else its samples.
import { factsOf } from './part-facts.ts';
import { sampleValue } from './shown-part.ts';

const valuesOf = (path: string, name: string): readonly (number | string)[] => {
  const property = factsOf(path).properties.find((one) => one.name === name);
  if (property === undefined) {
    throw new TypeError(`${path} has no property ${name}`);
  }
  const { answers, samples } = property;
  return answers.length > 0 ? answers : samples.map((sample) => sampleValue(property, sample));
};

const wordsOf = (path: string, name: string): readonly string[] => valuesOf(path, name).map(String);

export { valuesOf, wordsOf };
