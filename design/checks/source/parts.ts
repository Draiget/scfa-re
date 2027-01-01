// A part's file as the gates and both generators read it.
import type { Icon } from './icons.ts';
import type { Document } from './text.ts';
import { asList, asRecord, asText } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';

interface Property {
  readonly type: string;
  /** What it can be: the answers to a choice of its own or of the whole design, or the signs of its set. */
  readonly answers: readonly string[];
  readonly first: string | boolean;
  /** Whoever places the part can leave it out, and then nothing stands in its place. */
  readonly isOptional: boolean;
  readonly says: string;
  readonly samples: readonly string[];
}

interface States {
  /** Of these one alone is seen, the first that holds. */
  readonly instead: readonly string[];
  /** These are seen beside any other. */
  readonly together: readonly string[];
  /** What the player sees in each. */
  readonly says: UnknownRecord;
}

interface Rule {
  readonly when: string;
  readonly holds: string;
}

interface Part {
  /** The part on which it stands, whose states and cases of input are its own as well. */
  readonly builtOn: string | undefined;
  /** The parts this one is made of, as its file names them; the drawing is checked against this list. */
  readonly madeOf: readonly string[];
  /** What holds beside the cases of input, under a name for each. */
  readonly rules: Readonly<Record<string, Rule>>;
  /** The text property by which it is named aloud; empty when it has none. */
  readonly spokenName: string;
  /** What a person does with it, and the events that follow. */
  readonly input: UnknownRecord;
  /** `button`; the folder above it is the layer. */
  readonly name: string;
  /** Its level and group, from the folder it stands in. */
  readonly level: string;
  readonly group: string;
  readonly path: string;
  readonly document: Document;
  readonly properties: ReadonlyMap<string, Property>;
  readonly events: readonly string[];
  /** The names of the texts that it says by itself, whoever places it. */
  readonly words: readonly string[];
  readonly states: States;
}

const ENTRY = 'source.json';

/** A member file: `<level>/<group>/<name>/<name>.json`. */
const isMember = ({ name }: Document): boolean =>
  /^(?:primitives|components|widgets|layouts|screens)\/[a-z-]+\/(?<own>[a-z][a-z0-9-]*)\/\k<own>\.json$/u.test(name);

const textsOf = (value: unknown): readonly string[] => asList(value).map(String);

/** What a part can name that stands elsewhere in the source. */
interface Named {
  /** The answers to each choice: of the whole design by its name, of a part by `<level>/<group>/<part>/<choice>`. */
  readonly choices: ReadonlyMap<string, readonly string[]>;
  readonly icons: readonly Icon[];
}

/** The path of the member: its folder, `<level>/<group>/<name>`. */
const pathOf = ({ name }: Document): string => name.slice(0, name.lastIndexOf('/'));

const choicesIn = (entry: Document | undefined, parts: readonly Document[]): Named['choices'] => {
  const { modifiers } = asRecord(entry?.value);
  const ofDesign = Object.entries(asRecord(modifiers)).map(
    ([id, one]) => [id, Object.keys(asRecord(asRecord(one)['contexts']))] as const,
  );
  const ofParts = parts.flatMap((part) =>
    Object.entries(asRecord(asRecord(part.value)['properties'])).map(
      ([id, one]) => [`${pathOf(part)}/${id}`, Object.keys(asRecord(asRecord(one)['one-of']))] as const,
    ),
  );
  return new Map([...ofDesign, ...ofParts]);
};

const propertyIn = (value: unknown, { choices, icons }: Named): Property => {
  const given = asRecord(value);
  const first = given['default'];
  const signs = icons.filter(({ set }) => set === given['set']).map(({ id }) => id);
  return {
    answers: [...Object.keys(asRecord(given['one-of'])), ...signs, ...(choices.get(asText(given['of'])) ?? [])],
    first: typeof first === 'boolean' ? first : asText(first),
    isOptional: given['optional'] === true,
    samples: textsOf(given['samples']),
    says: asText(given['says']),
    type: asText(given['type']),
  };
};

const partIn = (document: Document, named: Named): Part => {
  const value = asRecord(document.value);
  const path = pathOf(document);
  const states = asRecord(value['states']);
  return {
    builtOn: typeof value['built-on'] === 'string' ? value['built-on'] : undefined,
    document,
    events: Object.keys(asRecord(value['events'])),
    group: path.split('/')[1] ?? '',
    input: asRecord(value['input']),
    level: path.split('/')[0] ?? '',
    madeOf: textsOf(value['made-of']),
    name: path.slice(path.lastIndexOf('/') + 1),
    path,
    properties: new Map(Object.entries(asRecord(value['properties'])).map(([id, one]) => [id, propertyIn(one, named)])),
    rules: Object.fromEntries(
      Object.entries(asRecord(value['rules'])).map(([id, one]) => {
        const rule = asRecord(one);
        return [id, { holds: asText(rule['holds']), when: asText(rule['when']) }] as const;
      }),
    ),
    spokenName: asText(value['spoken-name']),
    states: {
      instead: textsOf(states['instead']),
      says: asRecord(states['says']),
      together: textsOf(states['together']),
    },
    words: textsOf(value['words']),
  };
};

/** The same press asks each part for its own event, and only a part that can be disabled has the cases of that. */
const inputOn = (base: Part, { events, properties }: Part): UnknownRecord =>
  Object.fromEntries(
    Object.entries(base.input)
      .filter(([, one]) => Object.keys(asRecord(asRecord(one)['given'])).every((id) => properties.has(id)))
      .map(([id, one]) => [id, { ...asRecord(one), emits: asList(asRecord(one)['emits']).map(() => events[0]) }]),
  );

const withBase = (part: Part, parts: readonly Part[]): Part => {
  const base = parts.find(({ path }) => path === part.builtOn);
  return base === undefined ? part : { ...part, input: inputOn(base, part), states: base.states };
};

const partsIn = (documents: ReadonlyMap<string, Document>, icons: readonly Icon[]): readonly Part[] => {
  const own = [...documents.values()].filter((document) => isMember(document));
  const named = { choices: choicesIn(documents.get(ENTRY), own), icons };
  const parts = own.map((document) => partIn(document, named));
  return parts.map((part) => withBase(part, parts));
};

export { partsIn };
export type { Part, Property, Rule, States };
