// How what can be banned is named and shown: its words, its faction, its letters, and the unit that stands for a kind.
import { texts } from '#generated/foundations/values.ts';
import type { choices } from '#generated/foundations/values.ts';
import type { Catalogue, UnitLine } from './bans.ts';

type Faction = (typeof choices.faction)[number];

const FACTIONS = ['uef', 'aeon', 'cybran', 'seraphim'] as const satisfies readonly Faction[];
const FACTION_NAMES: readonly string[] = FACTIONS.map((faction) => texts[`factions/${faction}`]);

const factionOf = ({ faction }: Pick<UnitLine, 'faction'>): Faction => FACTIONS[faction] ?? FACTIONS[0];

const LETTERS = 3;

/** The first letters of a name, in the place of a picture. A word with a digit stands whole. */
const lettersOf = (name: string): string =>
  name
    .replaceAll(/[^A-Za-z0-9 -]/gu, '')
    .split(/[ -]+/u)
    .map((word) => (/\d/u.test(word) ? word : word.slice(0, 1)))
    .join('')
    .slice(0, LETTERS);

/** The whole name: the own name of a unit, where it has one, and what it is. */
const fullNameOf = ({ kind, name }: Pick<UnitLine, 'kind' | 'name'>): string =>
  kind === '' || kind === name ? name : `${name}: ${kind}`;

const dearestOf = (units: readonly UnitLine[]): UnitLine | undefined => {
  let [dearest] = units;
  for (const unit of units) {
    if ((unit.stats[0] ?? 0) > (dearest?.stats[0] ?? 0)) {
      dearest = unit;
    }
  }
  return dearest;
};

/** The costliest unit that a kind bans, of the own faction where it has one. */
const faceOf = ({ presets, units }: Catalogue, key: string, own: Faction): UnitLine | undefined => {
  const banned = (presets.get(key)?.bans ?? []).flatMap((place) => units[place] ?? []);
  const ours = banned.filter((unit) => factionOf(unit) === own);
  return dearestOf(ours.length > 0 ? ours : banned);
};

export { FACTIONS, FACTION_NAMES, faceOf, factionOf, fullNameOf, lettersOf };
export type { Faction };
