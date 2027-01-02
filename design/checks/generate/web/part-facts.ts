// What a part's file says beside its look: what it is for, its answers, its cases of input and its rules. The tests of the
// Part are made from them, and the catalogue shows them, so that neither writes them a second time.
import { asList, asRecord } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';
import type { Part } from '#checks/source/parts.ts';
import { typeName, variableName } from './part-types.ts';

/** Each case names every flag of the part and says whether the input goes on, so that its reader asks for nothing. */
const caseOf = (part: Part, one: UnknownRecord): UnknownRecord => {
  const flags = [...part.properties].filter(([, { type }]) => type === 'flag');
  const given = { ...Object.fromEntries(flags.map(([id, { first }]) => [id, first])), ...asRecord(one['given']) };
  return {
    ...one,
    emits: asList(one['emits']).map((event) => `on${typeName(String(event))}`),
    given: Object.fromEntries(Object.entries(given).map(([id, value]) => [variableName(id), value])),
    'passes-on': one['passes-on'] === true,
  };
};

/** By the names that the program has for them. */
const named = (part: Part, types: readonly string[], of: 'answers' | 'first'): UnknownRecord =>
  Object.fromEntries(
    [...part.properties].filter(([, { type }]) => types.includes(type)).map(([id, one]) => [variableName(id), one[of]]),
  );

const factsName = (part: Part): string => `${variableName(part.name)}Facts`;

const partFacts = (part: Part): string => {
  const { $description: says, events, rules, where } = asRecord(part.document.value);
  const facts = {
    answers: named(part, ['choice', 'shared-choice', 'sign'], 'answers'),
    choices: Object.keys(named(part, ['choice'], 'first')),
    events: part.events.map((event) => `on${typeName(event)}`),
    'events-say': Object.fromEntries(
      Object.entries(asRecord(events)).map(([event, meaning]) => [`on${typeName(event)}`, meaning]),
    ),
    flags: named(part, ['flag'], 'first'),
    group: part.group,
    input: Object.fromEntries(Object.entries(part.input).map(([id, one]) => [id, caseOf(part, asRecord(one))])),
    level: part.level,
    properties: [...part.properties].map(([id, { answers, first, isOptional, samples, says: meaning, type }]) => ({
      answers,
      first,
      isOptional,
      name: variableName(id),
      samples,
      says: meaning,
      type,
    })),
    rules: asRecord(rules),
    says,
    'spoken-name': part.spokenName,
    states: [...part.states.instead, ...part.states.together],
    'states-say': part.states.says,
    where,
  };
  return `export const ${factsName(part)} = ${JSON.stringify(facts, undefined, 2)} as const;\n`;
};

/** The facts of every part, so that no list of the parts is kept by hand. */
const allFacts = (parts: readonly Part[]): string => {
  const entries = parts.map((part) => `  '${part.path}': ${factsName(part)},\n`);
  return [
    ...parts.map((part) => `import { ${factsName(part)} } from './${part.path}.facts.ts';\n`),
    `\nexport const facts = {\n${entries.join('')}} as const;\n`,
  ].join('');
};

export { allFacts, partFacts };
