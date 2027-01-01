// Any part of the kit, shown from its file in the source: what it must be given comes from there, and its sample adds only
// What no value can say.
import { parts } from '#generated/parts.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import type { FunctionComponent, JSX } from 'preact';
import { factsOf } from './part-facts.ts';
import type { PropertyFacts } from './part-facts.ts';
import { nothing } from './sample.ts';
import type { Changes, Sample } from './sample.ts';

const samples = import.meta.glob<{ readonly sample: Sample }>(
  './samples/{primitives,components,widgets,screens}/*/*.tsx',
  {
    eager: true,
  },
);

const samplePaths = Object.keys(samples).map((path) => path.replaceAll(/^\.\/samples\/|\.tsx$/gu, ''));

const sampleOf = (path: string): Sample => samples[`./samples/${path}.tsx`]?.sample ?? {};

const words = new Map<string, string>(Object.entries(texts));

const components = new Map<string, unknown>(Object.entries(parts));

const isComponent = (value: unknown): value is FunctionComponent<Changes> => typeof value === 'function';

const componentOf = (path: string): FunctionComponent<Changes> => {
  const found = components.get(path);
  if (!isComponent(found)) {
    throw new TypeError(`the kit draws no part "${path}"`);
  }
  return found;
};

/** A sample as the part takes it: a number, or the words that a text has in the source. */
const sampleValue = ({ type }: PropertyFacts, sample: string): number | string =>
  type === 'number' ? Number(sample) : (words.get(sample) ?? sample);

const firstOf = (property: PropertyFacts): unknown => {
  const { answers, first, isOptional, samples: given, type } = property;
  if (type === 'flag' || first !== '') {
    return first;
  }
  const [sample] = given;
  if (sample !== undefined) {
    return sampleValue(property, sample);
  }
  return isOptional ? undefined : answers[0];
};

/** A place for a value in words, such as `{colour}`. */
const PLACE = /\{(?<name>[a-z]+)\}/gu;

/** Words with a place for a value take it from what else the part is given; where nothing else has that name, it is the first. */
const withValues = (given: Changes): Changes =>
  Object.fromEntries(
    Object.entries(given).map(([id, value]) => [
      id,
      typeof value === 'string'
        ? value.replaceAll(PLACE, (_all, name: string) => (name in given && name !== id ? String(given[name]) : '1'))
        : value,
    ]),
  );

/** All that the part is given when somebody changes this much. */
const givenTo = (path: string, changes: Changes = {}): Changes => {
  const { events, properties } = factsOf(path);
  const { follows, given } = sampleOf(path);
  const standing = {
    ...Object.fromEntries(properties.map((property) => [property.name, firstOf(property)])),
    ...given,
    ...changes,
  };
  return withValues({
    ...Object.fromEntries(events.map((event) => [event, nothing])),
    ...standing,
    ...follows?.(standing),
    ...changes,
  });
};

const showPart = (path: string, changes: Changes = {}): JSX.Element => h(componentOf(path), givenTo(path, changes));

export { givenTo, sampleOf, samplePaths, sampleValue, showPart };
