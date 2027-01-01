// Everything that the game takes from the source, as plain data under the names of the source. A colour is a list of red,
// Green, blue and how much can be seen, each from 0 to 1; a length is in the design's pixels, a time in milliseconds.
import { asRecord } from '#checks/record.ts';
import { extensionOf, isRaw } from '#checks/source/definitions.ts';
import type { Choice } from '#checks/source/definitions.ts';
import type { Part } from '#checks/source/parts.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { combinationsOf } from '#checks/source/values.ts';
import type { Value } from '#checks/source/values.ts';
import type { Plain, PlainTable } from './lua.ts';

const plainValue = (value: Value): Plain => {
  switch (value.kind) {
    case 'colour': {
      return value.colour;
    }
    case 'number': {
      return value.number;
    }
    case 'numbers': {
      return value.numbers;
    }
    case 'names': {
      return value.names;
    }
    case 'shadows': {
      return value.shadows.map(({ across, blur, colour, down, inside, spread }) => ({
        across,
        blur,
        colour,
        down,
        inside,
        spread,
      }));
    }
    default: {
      throw new Error('a value of an unknown kind');
    }
  }
};

/** The answers in the order of the choices, `uef/large`; empty for what stands always. */
const keyOf = (choices: readonly Choice[], answers: Readonly<Record<string, string>>): string =>
  choices.map(({ id }) => answers[id]).join('/');

/** Tokens that depend on the same choices lie in one group, with a table for each combination of the answers. */
const groupsOf = ({ definitions, values }: CheckedSource): readonly PlainTable[] => {
  const names = [...new Set(definitions.all.map(({ name }) => name))].filter((name) => !isRaw(definitions, name));
  const groups = Map.groupBy(names, (name) =>
    values
      .choicesOf(name)
      .map(({ id }) => id)
      .join('/'),
  );
  return [...groups.values()].map((group) => {
    const choices = values.choicesOf(group[0] ?? '');
    const tables = combinationsOf(choices).map((answers): readonly [string, PlainTable] => [
      keyOf(choices, answers),
      Object.fromEntries(group.map((name) => [name, plainValue(values.valueOf(name, answers))])),
    ]);
    return { by: choices.map(({ id }) => id), values: Object.fromEntries(tables) };
  });
};

const plainRecord = (value: unknown): PlainTable =>
  Object.fromEntries(
    Object.entries(asRecord(value)).map(([key, one]) => [key, typeof one === 'boolean' ? one : String(one)]),
  );

const partOf = ({
  builtOn,
  events,
  group,
  level,
  madeOf,
  properties,
  rules,
  spokenName,
  states,
}: Part): PlainTable => ({
  ...(builtOn === undefined ? {} : { 'built-on': builtOn }),
  events,
  group,
  level,
  'made-of': madeOf,
  rules: Object.fromEntries(
    Object.entries(rules).map(([id, rule]): readonly [string, PlainTable] => [
      id,
      { holds: rule.holds, when: rule.when },
    ]),
  ),
  ...(spokenName === '' ? {} : { 'spoken-name': spokenName }),
  properties: Object.fromEntries(
    [...properties].map(([id, { answers, first, isOptional, type }]): readonly [string, PlainTable] => {
      if (type === 'flag') {
        return [id, { first, type }];
      }
      if (type === 'choice') {
        return [id, { answers, first, type }];
      }
      return [id, answers.length > 0 ? { answers, optional: isOptional, type } : { optional: isOptional, type }];
    }),
  ),
  states: { instead: states.instead, together: states.together },
});

/** The signs as the game draws them: by set and name, with their paths and the square they stand in. */
const iconsOf = ({ icons }: CheckedSource): PlainTable =>
  Object.fromEntries(
    [...Map.groupBy(icons, ({ set }) => set)].map(([set, own]): readonly [string, PlainTable] => [
      set,
      Object.fromEntries(
        own.map(({ areas, box, id, lines }): readonly [string, PlainTable] => [id, { areas, box, lines }]),
      ),
    ]),
  );

/** The pages as the game reaches them: what each is made of and where it leads. */
const pagesOf = ({ pages }: CheckedSource): PlainTable =>
  Object.fromEntries(
    pages.map((page): readonly [string, PlainTable] => [
      page.id,
      {
        ...(page.from === undefined ? {} : { from: page.from }),
        'leads-to': Object.fromEntries(page.leadsTo.map(({ says: how, to }) => [to, how])),
        modes: Object.fromEntries(
          page.modes.map(({ answers, id: mode, says }) => [
            mode,
            { answers: Object.fromEntries(answers.map(({ id: answer, says: meaning }) => [answer, meaning])), says },
          ]),
        ),
        name: page.name,
        'opened-by': page.openedBy,
        parts: page.parts,
        says: page.says,
        words: page.words,
      },
    ]),
  );

const gameData = (source: CheckedSource): PlainTable => {
  const { definitions, parts, texts } = source;
  const { insets, previews } = extensionOf(definitions.entry.value);
  const devices = Object.entries(asRecord(previews)).map(([device, chosen]): readonly [string, PlainTable] => [
    device,
    plainRecord(chosen),
  ]);
  const { sides } = asRecord(insets);
  return {
    choices: definitions.choices.map(({ answers, id }) => ({ answers, id })),
    groups: source.levels.map((level) => ({
      'built-of': level.builtOf,
      groups: level.groups.map((group) => ({
        'add-when': group.addWhen,
        common: group.common,
        id: group.id,
        instead: group.instead,
        name: group.name,
      })),
      id: level.id,
      name: level.name,
      question: level.question,
      says: level.says,
    })),
    icons: iconsOf(source),
    insets: Array.isArray(sides) ? sides.map(String) : [],
    pages: pagesOf(source),
    parts: Object.fromEntries(parts.map((part) => [part.path, partOf(part)])),
    previews: Object.fromEntries(devices),
    texts: Object.fromEntries(texts.map(({ english, name }) => [name, english])),
    values: groupsOf(source),
  };
};

export { gameData };
