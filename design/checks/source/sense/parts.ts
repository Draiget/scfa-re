// Gate 4, parts: what a part names is there: its answers, events, states and samples.
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord } from '#checks/record.ts';
import type { LevelDef } from '#checks/source/groups.ts';
import type { Part } from '#checks/source/parts.ts';
import { refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';
import { checkLevels, checkPlace } from './groups.ts';

interface Known {
  readonly levels: readonly LevelDef[];
  readonly parts: readonly Part[];
  /** The names of the texts. */
  readonly texts: ReadonlySet<string>;
}

/**
 * An element that answers to a press itself says its name to a screen reader, and has the cases of input that prove it.
 * What is made of such elements passes their events on without cases of its own.
 */
const checkControl = (part: Part, parts: readonly Part[]): readonly Finding[] => {
  const { builtOn, document, input, properties } = part;
  const ownInput = Object.keys(asRecord(asRecord(document.value)['input'])).length > 0;
  const directGroup =
    part.level === 'primitives'
      ? part.group === 'interaction'
      : part.level === 'components' && ['actions', 'input', 'navigation', 'selection'].includes(part.group);
  // What is made of a component control passes that control's events on, as the ways out of the room pass on the
  // Buttons in them. Standing on the primitive pressable is direct, not passing on.
  const passesOn = part.madeOf.some((path) => {
    const other = parts.find(({ path: own }) => own === path);
    return other?.level === 'components' && other.events.length > 0;
  });
  // A direct control is known by its group alone: the fields it must then have are demanded below, never the other way round.
  const itself = builtOn !== undefined || ownInput || (directGroup && !passesOn);
  const events = itself ? part.events : [];
  const spoken = String(asRecord(document.value)['spoken-name']);
  const base = parts.find(({ path }) => path === builtOn);
  const needed: readonly (readonly [holds: boolean, key: string, allowed: string])[] = [
    [events.length === 0 || properties.get(spoken)?.type === 'text', 'spoken-name', 'a property of the type text'],
    [
      builtOn === undefined || (base !== undefined && base.builtOn === undefined),
      'built-on',
      'a part that stands alone',
    ],
    [events.length === 0 || Object.keys(input).length > 0, 'events', 'events with cases of input, own or built-on'],
  ];
  return needed.filter(([holds]) => !holds).map(([, key, allowed]) => refuse({ allowed, document, keys: [key] }));
};

const A_TEXT = 'a file below foundations/words/ and a key in it';

const checkNames = (part: Part, texts: ReadonlySet<string>, partPaths: ReadonlySet<string>): readonly Finding[] => {
  const { document, madeOf, properties, words } = part;
  const found: Finding[] = [];
  const need = (holds: boolean, keys: readonly string[], allowed: string): void => {
    if (!holds) {
      found.push(refuse({ allowed, document, keys }));
    }
  };

  const spoken = part.spokenName;
  need(spoken === '' || properties.get(spoken)?.type === 'text', ['spoken-name'], 'a property of the type text');
  for (const [index, name] of madeOf.entries()) {
    need(partPaths.has(name), ['made-of', String(index)], 'a part: the path of a file below its level/group/ folder');
  }
  for (const [index, name] of words.entries()) {
    need(texts.has(name), ['words', String(index)], A_TEXT);
  }
  for (const [id, { answers, first, samples, type }] of properties) {
    if (type === 'choice') {
      need(answers.includes(String(first)), ['properties', id, 'default'], answers.join(', '));
    }
    if (type === 'sign') {
      need(answers.length > 0, ['properties', id, 'set'], 'a file below foundations/icons/');
    }
    if (type === 'shared-choice') {
      need(
        answers.length > 0,
        ['properties', id, 'of'],
        'a choice in source.json, or one of a part as level/group/part/choice',
      );
    }
    if (type === 'text') {
      for (const [index, sample] of samples.entries()) {
        need(texts.has(sample), ['properties', id, 'samples', String(index)], A_TEXT);
      }
    }
  }
  return found;
};

const isAnswer = ({ properties }: Part, id: string, answer: unknown): boolean => {
  const property = properties.get(id);
  return property?.type === 'choice'
    ? property.answers.includes(String(answer))
    : typeof answer === 'boolean' && property?.type === 'flag';
};

const checkInput = (part: Part): readonly Finding[] =>
  Object.entries(asRecord(asRecord(part.document.value)['input'])).flatMap(([id, given]) => {
    const { emits, given: answers } = asRecord(given);
    const { document } = part;
    return [
      ...asList(emits).flatMap((event, index) =>
        part.events.includes(String(event))
          ? []
          : [refuse({ allowed: part.events.join(', '), document, keys: ['input', id, 'emits', String(index)] })],
      ),
      ...Object.entries(asRecord(answers)).flatMap(([name, answer]) =>
        isAnswer(part, name, answer)
          ? []
          : [refuse({ allowed: 'a property and one of its answers', document, keys: ['input', id, 'given', name] })],
      ),
    ];
  });

const checkStates = ({ builtOn, document, states }: Part): readonly Finding[] => {
  const all = builtOn === undefined ? [...states.instead, ...states.together] : [];
  const { says } = asRecord(asRecord(document.value)['states']);
  const said = Object.keys(asRecord(says));
  const isWhole = new Set(all).size === all.length && all.toSorted().join(',') === said.toSorted().join(',');
  return isWhole
    ? []
    : [refuse({ allowed: `each state once, and a sentence for each`, document, keys: ['states', 'says'] })];
};

const checkPart = (part: Part, { levels, parts, texts }: Known): readonly Finding[] => [
  ...checkPlace(part, levels, parts),
  ...checkControl(part, parts),
  ...checkNames(part, texts, new Set(parts.map(({ path }) => path))),
  ...checkInput(part),
  ...checkStates(part),
];

/** The levels in their order, and no two elements of one name: their addresses carry the name alone. */
const checkGroups = (levels: readonly LevelDef[], parts: readonly Part[], document: Document): readonly Finding[] => [
  ...checkLevels(levels, document),
  ...[...Map.groupBy(parts, ({ name }) => name)]
    .filter(([, own]) => own.length > 1)
    .flatMap(([, own]) =>
      own.map((part) =>
        refuse({ allowed: 'a name that no other element bears', document: part.document, keys: ['$description'] }),
      ),
    ),
];

export { checkGroups, checkPart };
