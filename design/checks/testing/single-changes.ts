// Single changes at places picked by chance in the source: a value of another kind, an empty one, another name, or a value
// That is only a little different. The same start gives the same changes again.
import type { SourceFile } from '#checks/files/files.ts';
import { at } from '#checks/source/refusal.ts';

interface SingleChange {
  readonly name: string;
  /** What was done, and where: for the message of the test. */
  readonly says: string;
  readonly text: string;
}

type Way = (old: unknown) => unknown;

/** One that takes its value from another, which can be a number: a number of its own is right there too. */
const REFERENCE = /^\{.*\}$/u;

const ofAnotherKind: Way = (old) => {
  if (typeof old !== 'string') {
    return String(old);
  }
  return REFERENCE.test(old) ? true : 1;
};

/** None of them can be right, whatever stands there. */
const WRONG: Readonly<Record<string, Way>> = {
  'a list in its place': (old) => (Array.isArray(old) ? {} : []),
  'an empty text in its place': () => '',
  'the wrong kind': ofAnotherKind,
};

/** They can be right: then something else comes out of the generators. */
const OTHER: Readonly<Record<string, Way>> = {
  'a letter less': (old) => (typeof old === 'string' ? old.slice(0, -1) : old),
  'one more': (old) => (typeof old === 'number' ? old + 1 : old),
  'the other flag': (old) => (typeof old === 'boolean' ? !old : old),
};

/** Whoever reads them is a person, so that a check cannot judge them. Samples are not prose: the gates judge their names, so a wrong kind there is refused like anywhere else. */
const PROSE = /^(?:\$description|description|says|where|holds|when|anatomy|rules|events|one-of|\$schema)$/u;

const placesIn = (value: unknown, keys: readonly string[] = []): readonly (readonly string[])[] => {
  const inside = typeof value === 'object' && value !== null ? Object.entries(value) : [];
  return [
    ...(keys.length === 0 ? [] : [keys]),
    ...inside.filter(([key]) => !PROSE.test(key)).flatMap(([key, one]) => placesIn(one, [...keys, key])),
  ];
};

const MODULUS = 2_147_483_647;
const FACTOR = 48_271;

/** The way of Lehmer: the next of a row that looks like chance. */
const nextOf = (number: number): number => (number * FACTOR) % MODULUS;

const changed = (file: SourceFile, keys: readonly string[], way: Way): string => {
  const value: unknown = JSON.parse(file.text);
  const holder = at(value, keys.slice(0, -1));
  const key = keys.at(-1) ?? '';
  if (typeof holder === 'object' && holder !== null) {
    Reflect.set(holder, key, way(at(holder, [key])));
  }
  return JSON.stringify(value, undefined, 2);
};

/** As many changes as asked for, one after the other from the start. */
const singleChanges = (
  files: readonly SourceFile[],
  ways: Readonly<Record<string, Way>>,
  { count, start }: { readonly count: number; readonly start: number },
): readonly SingleChange[] => {
  const places = files.flatMap((file) => placesIn(JSON.parse(file.text)).map((keys) => ({ file, keys })));
  const all = Object.entries(ways);
  const changes: SingleChange[] = [];
  let chance = start;
  while (changes.length < count) {
    chance = nextOf(chance);
    const place = places[chance % places.length];
    chance = nextOf(chance);
    const way = all[chance % all.length];
    if (place !== undefined && way !== undefined) {
      const text = changed(place.file, place.keys, way[1]);
      changes.push({ name: place.file.name, says: `${place.file.name} ${place.keys.join(' > ')}: ${way[0]}`, text });
    }
  }
  return changes;
};

export { OTHER, singleChanges, WRONG };
export type { SingleChange };
