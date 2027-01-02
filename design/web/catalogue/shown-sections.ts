// Two sections of the design as the viewer takes them: the foundations, and every part with what it is made of.
import { foundations } from '#generated/foundations.ts';
import { madeOf } from '#generated/part-uses.ts';
import type { FoundationGroup, FoundationValue, Property, ShownPart } from '@scfa-design/preview';
import { allFacts } from './part-facts.ts';
import type { PropertyFacts } from './part-facts.ts';
import { sampleOf } from './shown-part.ts';
import { typefaceShown } from './typeface.tsx';

type GeneratedGroup = (typeof foundations)[number];
type GeneratedMember = GeneratedGroup['members'][number];
type GeneratedValue = GeneratedMember['values'][number];

/** `player-row` in the source is "Player row" for a reader. */
const nameOf = (id: string): string => `${id.slice(0, 1).toUpperCase()}${id.slice(1).replaceAll('-', ' ')}`;

const colourOf = (value: GeneratedValue): string | undefined => ('colour' in value ? value.colour : undefined);

const iconOf = (value: GeneratedValue): FoundationValue['icon'] => ('icon' in value ? value.icon : undefined);

const textOf = (value: GeneratedValue): string | undefined => ('text' in value ? value.text : undefined);

const subgroupOf = (member: GeneratedMember): string | undefined =>
  'subgroup' in member ? member.subgroup : undefined;

const foundationsShown: readonly FoundationGroup[] = foundations.map((group) => ({
  id: group.id,
  members: group.members.map((member) => ({
    id: member.id,
    name: nameOf(member.id),
    says: member.says,
    shown: group.id === 'typeface' ? typefaceShown(member.values) : undefined,
    subgroup: subgroupOf(member),
    values: member.values.map((value) => {
      const colour = colourOf(value);
      const icon = iconOf(value);
      const text = textOf(value);
      return {
        ...(colour === undefined ? {} : { colour }),
        ...(icon === undefined ? {} : { icon }),
        id: value.id,
        name: value.name,
        says: value.says,
        ...(text === undefined ? {} : { text }),
      };
    }),
  })),
  name: group.name,
  says: group.says,
}));

const idOf = (path: string): string => path.replace(/^.*\//u, '');

const pathOf = (id: string): string => allFacts.find(([path]) => idOf(path) === id)?.[0] ?? id;

const KINDS: Readonly<Record<string, Property['kind']>> = { flag: 'flag', number: 'number', text: 'text' };

const standardOf = (type: string, first: PropertyFacts['first']): string => {
  if (type !== 'flag') {
    return String(first);
  }
  return first === true ? 'on' : 'off';
};

const propertyOf = ({ answers, first, isOptional, name, says, type }: PropertyFacts): Property => ({
  answers,
  isOptional,
  kind: KINDS[type] ?? 'choice',
  name,
  says,
  standard: standardOf(type, first),
});

const uses = new Map<string, readonly string[]>(Object.entries(madeOf));

const partsShown: readonly ShownPart[] = allFacts.map(([path, facts]) => ({
  events: facts.events.map((event) => ({ id: event, says: facts['events-say'][event] ?? '' })),
  group: facts.group,
  id: idOf(path),
  layout: sampleOf(path).layout ?? 'row',
  level: facts.level,
  madeOf: (uses.get(path) ?? []).map((one) => idOf(one)),
  name: nameOf(idOf(path)),
  properties: facts.properties.map(propertyOf),
  rules: Object.entries(facts.rules).map(([id, { holds, when }]) => ({ id, says: `${when}: ${holds}` })),
  // The sentence begins with the name that the part has in the code.
  says: facts.says.replace(/^\w+: (?<first>.)/u, (_all, first: string) => first.toUpperCase()),
  where: facts.where,
}));

export { foundationsShown, idOf, partsShown, pathOf };
