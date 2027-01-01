// What a press makes of the choices: each answers with the choices that stand afterwards.
import { bansOf } from './bans.ts';
import type { Bans, Catalogue } from './bans.ts';

type Choices = readonly string[];

const hasAll = (choices: Choices, keys: Choices): boolean => keys.every((key) => choices.includes(key));

/** Whether the choices are this set and nothing else. */
const isSet = (choices: Choices, keys: Choices): boolean => keys.length === choices.length && hasAll(choices, keys);

const withKey = (choices: Choices, key: string): Choices =>
  choices.includes(key) ? choices.filter((one) => one !== key) : [...choices, key];

/** A ready set joins what is chosen, and is taken out again where all of it stands already. */
const withReady = (choices: Choices, keys: Choices): Choices => {
  const others = choices.filter((key) => !keys.includes(key));
  return hasAll(choices, keys) ? others : [...others, ...keys];
};

/** A set of the player takes the place of what is chosen. */
const withSet = (choices: Choices, keys: Choices): Choices => (isSet(choices, keys) ? [] : keys);

/** Bans each of these units by itself, or allows them where all are banned. What a preset bans stays banned. */
const withPlaces = (catalogue: Catalogue, choices: Choices, places: readonly number[]): Choices => {
  const { marks } = bansOf(catalogue, choices);
  const free = places.filter((place) => marks[place] === 0);
  const idOf = (place: number): string => catalogue.units[place]?.id ?? '';
  if (free.length > 0) {
    return [...new Set([...choices, ...free.map((place) => idOf(place))])];
  }
  const ids = new Set(places.map((place) => idOf(place)));
  return choices.filter((key) => !ids.has(key));
};

const areAllBanned = ({ marks }: Bans, places: readonly number[]): boolean =>
  places.every((place) => marks[place] !== 0);

/** The names of the presets that ban a unit, in the order in which they were chosen. */
const presetsOn = ({ presets }: Catalogue, choices: Choices, place: number): readonly string[] =>
  choices.flatMap((key) => {
    const preset = presets.get(key);
    return preset?.bans.includes(place) === true ? [preset.name] : [];
  });

export { areAllBanned, hasAll, isSet, presetsOn, withKey, withPlaces, withReady, withSet };
export type { Choices };
