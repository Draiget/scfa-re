// Gate 4, references: each leads to something that is there, of a fitting kind, and one step down. A token of a part is
// Made from raw values and from those with a meaning, a meaning from raw values alone, and a raw value names nothing, so
// That no reference can run in a circle.
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord } from '#checks/record.ts';
import { isOfPart, isRaw, isReference, nameIn } from '#checks/source/definitions.ts';
import type { Definition, Definitions } from '#checks/source/definitions.ts';
import { refuse } from '#checks/source/refusal.ts';
import type { Refusal } from '#checks/source/refusal.ts';

/** The type of each token that may be named, by its name. */
type Kinds = ReadonlyMap<string, string>;

interface Reference extends Omit<Refusal, 'allowed'> {
  readonly value: unknown;
  readonly types: readonly string[];
}

const checkReference = ({ document, keys, types, value }: Reference, kinds: Kinds): readonly Finding[] => {
  const kind = isReference(value) ? kinds.get(nameIn(value)) : undefined;
  return kind !== undefined && types.includes(kind)
    ? []
    : [
        refuse({
          allowed: `a name that is there and further down, of the type ${types.join(' or ')}`,
          document,
          keys,
        }),
      ];
};

const extensionKeys = ['$extensions', 'io.github.draiget.scfa-re'];

const placesOf = ({ document, keys, made, type, value }: Definition): readonly Reference[] => {
  const places: Reference[] = [];
  if (isReference(value)) {
    places.push({ document, keys: [...keys, '$value'], types: [type], value });
  }
  if ('mix' in made) {
    const inside = [...keys, ...extensionKeys, 'mix', 'with'];
    places.push({ document, keys: inside, types: ['color'], value: asRecord(made['mix'])['with'] });
  }
  if (type === 'shadow') {
    places.push(
      ...asList(value).map((one, index) => ({
        document,
        keys: [...keys, '$value', String(index), 'color'],
        types: ['color'],
        value: asRecord(one)['color'],
      })),
    );
  }
  return places;
};

const checkMade = ({ document, keys, made, type }: Definition): readonly Finding[] => {
  const isFitting = Object.keys(made).every((name) => (name === 'unit' ? type === 'number' : type === 'color'));
  return isFitting
    ? []
    : [refuse({ allowed: 'mix and opacity for a colour, a unit for a number', document, keys: [...keys, '$type'] })];
};

/** Whoever reads the name of a part's token knows which file holds it. */
const checkOwner = (one: Definition): readonly Finding[] => {
  const { document, keys, name, ofPart } = one;
  const owner = `${ofPart ?? ''}-`;
  return isOfPart(one) && !name.startsWith(owner)
    ? [refuse({ allowed: `a name that begins with ${owner}`, document, keys })]
    : [];
};

const checkTokenReferences = (definitions: Definitions): readonly Finding[] => {
  const raw: Kinds = new Map(
    definitions.all.filter(({ name }) => isRaw(definitions, name)).map(({ name, type }) => [name, type]),
  );
  const shared: Kinds = new Map(definitions.all.filter((one) => !isOfPart(one)).map(({ name, type }) => [name, type]));
  return definitions.all.flatMap((one) => {
    const { document, keys, name, type, value } = one;
    const places = placesOf(one);
    if (raw.has(name)) {
      return places.map((place) => refuse({ ...place, allowed: 'a value of its own, as this token is a raw one' }));
    }
    const isLoose = type === 'color' && !isReference(value);
    return [
      ...checkMade(one),
      ...checkOwner(one),
      ...places.flatMap((place) => checkReference(place, isOfPart(one) ? shared : raw)),
      ...(isLoose
        ? [refuse({ allowed: 'the name of another colour in braces', document, keys: [...keys, '$value'] })]
        : []),
    ];
  });
};

export { checkTokenReferences };
