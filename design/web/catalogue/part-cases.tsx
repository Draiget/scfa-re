// All cases of a part, made from its file in the source: its states, each answer to each choice, each flag on and off, each
// Sample of its texts and numbers, and the scenes of its sample.
import type { PartCase, Specimen } from '@scfa-design/preview';
import type { JSX, VNode } from 'preact';
import { factsOf } from './part-facts.ts';
import type { PartFacts, PropertyFacts } from './part-facts.ts';
import { sampleOf, sampleValue, showPart } from './shown-part.ts';
import type { Changes, Place } from './sample.ts';
import styles from './stage.module.css';

const inPlace = (shown: VNode, place: Place | undefined): JSX.Element =>
  place === undefined ? shown : <div class={styles[place]}>{shown}</div>;

interface SpecimenGiven {
  readonly changes: Changes;
  readonly name: string;
  readonly path: string;
  readonly state: string | undefined;
}

const specimen = ({ changes, name, path, state }: SpecimenGiven): Specimen => {
  const shown = inPlace(showPart(path, changes), sampleOf(path).place);
  return { name, shown: state === undefined ? shown : <div data-shown={state}>{shown}</div> };
};

/** The answers to the first choice that is the part's own: it looks different in each of them, so each state is shown there. */
const kindsOf = ({ answers, choices: [first] }: PartFacts): readonly (readonly [string, Changes])[] =>
  first === undefined
    ? [['', {}]]
    : (answers[first] ?? []).map((answer): readonly [string, Changes] => [answer, { [first]: answer }]);

const stateCases = (path: string, facts: PartFacts): readonly PartCase[] =>
  facts.states.map((state) => ({
    group: 'States',
    id: `states/${state}`,
    name: state,
    says: facts['states-say'][state] ?? '',
    specimens: kindsOf(facts).map(([name, changes]) =>
      state in facts.flags
        ? specimen({ changes: { ...changes, [state]: true }, name, path, state: undefined })
        : specimen({ changes, name, path, state }),
    ),
  }));

const withoutIt = (path: string, { isOptional, name }: PropertyFacts): readonly Specimen[] =>
  isOptional ? [specimen({ changes: { [name]: undefined }, name: 'none', path, state: undefined })] : [];

const specimensOf = (path: string, property: PropertyFacts): readonly Specimen[] => {
  const { answers, name, samples, type } = property;
  if (type === 'flag') {
    return [false, true].map((value) =>
      specimen({ changes: { [name]: value }, name: value ? 'on' : 'off', path, state: undefined }),
    );
  }
  const values = samples.map((sample) => sampleValue(property, sample));
  return [
    ...answers.map((answer) => specimen({ changes: { [name]: answer }, name: answer, path, state: undefined })),
    ...values.map((value) => specimen({ changes: { [name]: value }, name: String(value), path, state: undefined })),
    ...withoutIt(path, property),
  ];
};

const propertyCases = (path: string, { properties, states }: PartFacts): readonly PartCase[] =>
  properties
    .filter(({ name }) => !states.includes(name))
    .map((property) => ({
      group: 'Properties',
      id: `properties/${property.name}`,
      name: property.name,
      says: property.says,
      specimens: specimensOf(path, property),
    }))
    // One that has a single sample looks as it does everywhere else on the page.
    .filter(({ specimens }) => specimens.length > 1);

const sceneCases = (path: string): readonly PartCase[] =>
  Object.entries(sampleOf(path).scenes ?? {}).map(([name, { given, place }]) => ({
    group: 'Together',
    id: `together/${name}`,
    name,
    says: '',
    specimens: [{ name: '', shown: inPlace(showPart(path, given), place ?? sampleOf(path).place) }],
  }));

const casesOf = (path: string): readonly PartCase[] => {
  const facts = factsOf(path);
  return [...stateCases(path, facts), ...propertyCases(path, facts), ...sceneCases(path)];
};

/** The part as somebody set it with the controls of its page. */
const livePart = (path: string, settings: Changes): JSX.Element =>
  inPlace(showPart(path, settings), sampleOf(path).place);

export { casesOf, livePart };
