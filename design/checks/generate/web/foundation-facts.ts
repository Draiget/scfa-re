// The foundations as the web takes them: every group in groups.json, its files as members, and what each holds.
// A member of a theme file comes resolved with that file's own answer, so that a page shows the colours of its theme.
import { asRecord, asText } from '#checks/record.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import type { Definition } from '#checks/source/definitions.ts';
import type { Document } from '#checks/source/text.ts';
import type { Value } from '#checks/source/values.ts';

type Fact = Readonly<Record<string, unknown>>;

const PERCENT = 100;

/** The places after the point a channel is shown at: four are finer than any screen. */
const FRACTION_DIGITS = 4;

/** A file beside its part stands four segments deep: level, group, part, file. */
const BESIDE_DEPTH = 4;

/** How much of what a file holds is shown in its row. */
const TEXT_LIMIT = 120;

/** The folders of the foundations a group of them stands in, by the group. */
const FOLDERS: Readonly<Record<string, string>> = {
  limits: 'foundations/limits/',
  themes: 'foundations/themes/',
  words: 'foundations/words/',
};

/** A channel as a percentage, at the precision the source gives it: four places are finer than any screen. */
const percentOf = (one: number): string => `${String(Number((one * PERCENT).toFixed(FRACTION_DIGITS)))}%`;

const displayOf = (value: Value): { readonly colour?: string; readonly text: string } => {
  if (value.kind === 'colour') {
    const [red, green, blue, seen] = value.colour;
    const part = (one: number): string => percentOf(one);
    return { colour: `rgb(${part(red)} ${part(green)} ${part(blue)} / ${String(seen)})`, text: '' };
  }
  if (value.kind === 'names') {
    return { text: value.names.join(', ') };
  }
  if (value.kind === 'numbers') {
    return { text: value.numbers.join(', ') };
  }
  if (value.kind === 'shadows') {
    return { text: `${String(value.shadows.length)} shadows` };
  }
  return { text: String(value.number) };
};

const valuesOf = (source: CheckedSource, file: string): readonly Fact[] => {
  // Each member shown in the choice context of its own file, once: a theme file shows its own answers,
  // And a file read under two contexts gives one row, not two.
  const own = new Map<string, Definition>();
  for (const definition of source.definitions.all.filter(({ document }) => document.name === file)) {
    if (!own.has(definition.name)) {
      own.set(definition.name, definition);
    }
  }
  return [...own.values()].map((definition: Definition) => {
    const answers =
      definition.choice === undefined || definition.answer === undefined
        ? {}
        : { [definition.choice]: definition.answer };
    const shown = displayOf(source.values.valueOf(definition.name, answers));
    return {
      ...(shown.colour === undefined ? {} : { colour: shown.colour }),
      id: definition.name,
      name: definition.name,
      says: definition.description ?? '',
      text: shown.text,
      type: definition.type,
    };
  });
};

const baseOf = (file: string): string => file.slice(file.lastIndexOf('/') + 1, -'.json'.length);

const saysOf = (document: Document | undefined): string => asText(asRecord(document?.value)['$description']);

interface Member {
  readonly file: string;
  readonly id?: string;
  readonly source: CheckedSource;
  readonly subgroup?: string;
}

const memberOf = ({ file, id, source, subgroup }: Member): Fact => ({
  ...(subgroup === undefined ? {} : { subgroup }),
  id: id ?? baseOf(file),
  says: saysOf(source.documents.get(file)),
  values: valuesOf(source, file),
});

const tokenMembers = (source: CheckedSource): readonly Fact[] => {
  const names = [...source.documents.keys()];
  const palette = names
    .filter((name) => name.startsWith('foundations/tokens/palette/'))
    .toSorted()
    .map((file) => memberOf({ file, source, subgroup: 'What every value is made from' }));
  const purpose = names
    .filter((name) => name.startsWith('foundations/tokens/purpose/'))
    .toSorted()
    .map((file) => memberOf({ file, source, subgroup: 'Values by what they are for' }));
  const own = names
    .filter((name) => {
      const parts = name.split('/');
      return (
        parts.length === BESIDE_DEPTH &&
        ['primitives', 'components', 'widgets', 'layouts', 'screens'].includes(parts[0] ?? '') &&
        parts[3] !== `${parts[2] ?? ''}.json`
      );
    })
    .map((file) => {
      const parts = file.split('/');
      const base = parts[3] ?? '';
      return { file, id: base === 'tokens.json' ? (parts[2] ?? baseOf(file)) : baseOf(file) };
    })
    .toSorted((one, other) => one.id.localeCompare(other.id))
    .map(({ file, id }) => memberOf({ file, id, source, subgroup: 'Values of one component' }));
  return [...palette, ...purpose, ...own];
};

interface Flat {
  readonly name: string;
  readonly record: Fact;
}

/** A value of a file flattened to its leaves: each leaf, or an empty record, at the name of its path. */
const flatOf = (given: unknown, name: string): readonly Flat[] => {
  const record = asRecord(given);
  const keys = Object.keys(record);
  const leaf = keys.some((key) => ['english', 'least', 'most', 'says', 'step', 'unit', 'where'].includes(key));
  if (leaf || keys.length === 0) {
    return [{ name, record }];
  }
  return Object.entries(record)
    .filter(([key]) => !key.startsWith('$'))
    .flatMap(([key, inside]) => flatOf(inside, name === '' ? key : `${name}/${key}`));
};

const plainValuesOf = (document: Document): readonly Fact[] => {
  const flat = flatOf(document.value, '');
  return flat.map(({ name, record }) => {
    const bounds = [record['least'], record['most'], record['step']]
      .filter((one) => one !== undefined)
      .map(String)
      .join(' / ');
    const english = asText(record['english']);
    const letters = record['most-letters'];
    const withLetters =
      english === '' || typeof letters !== 'number' ? english : `${english} (at most ${String(letters)} letters)`;
    const spelled = Object.entries(record)
      .map(([key, one]) => `${key}: ${JSON.stringify(one)}`)
      .join('; ')
      .slice(0, TEXT_LIMIT);
    const text = withLetters || bounds || asText(record['says']) || spelled;
    return { id: name, name, says: asText(record['where']) || asText(record['says']), text };
  });
};

const membersOf = (source: CheckedSource, groupId: string): readonly Fact[] => {
  if (groupId === 'tokens') {
    return tokenMembers(source);
  }
  if (groupId === 'icons') {
    return [...new Set(source.icons.map(({ set }) => set))].toSorted().map((set) => {
      const own = source.icons.filter(({ set: other }) => other === set);
      const [first] = own;
      return {
        id: set,
        says: saysOf(first?.document),
        values: own.map(({ areas, box, id, lines }) => ({ icon: { areas, box, lines }, id, name: id, says: '' })),
      };
    });
  }
  const folder = FOLDERS[groupId] ?? 'foundations/typeface/';
  return [...source.documents.values()]
    .filter(({ name }) => name.startsWith(folder))
    .toSorted((one, other) => one.name.localeCompare(other.name))
    .map((document) => {
      const defined = valuesOf(source, document.name);
      return {
        id: baseOf(document.name),
        says: saysOf(document),
        values: defined.length > 0 ? defined : plainValuesOf(document),
      };
    });
};

const foundationsFacts = (source: CheckedSource): string => {
  const level = source.levels.find(({ id }) => id === 'foundations');
  const facts = (level?.groups ?? []).map((group) => ({
    id: group.id,
    members: membersOf(source, group.id),
    name: group.name,
    says: group.common,
  }));
  return `export const foundations = ${JSON.stringify(facts, undefined, 2)} as const;\n`;
};

export { foundationsFacts };
