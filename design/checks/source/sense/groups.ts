// Gate 4, structure: the levels stand in their order, each element stands in a level and a group of that level that
// Groups.json names, and what an element is built on stands no higher than its level allows.
import type { Finding } from '#checks/finding.ts';
import { asRecord, asText } from '#checks/record.ts';
import type { LevelDef } from '#checks/source/groups.ts';
import type { Part } from '#checks/source/parts.ts';
import { refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';

const LEVELS: readonly string[] = ['foundations', 'primitives', 'components', 'widgets', 'layouts', 'screens'];

const BUILT_OF: ReadonlyMap<string, readonly string[]> = new Map([
  ['foundations', []],
  ['primitives', ['foundations']],
  ['components', ['foundations', 'primitives', 'components']],
  ['widgets', ['foundations', 'primitives', 'components']],
  ['layouts', ['foundations', 'primitives', 'components', 'widgets']],
  ['screens', ['foundations', 'primitives', 'components', 'widgets', 'layouts']],
]);

const checkLevels = (levels: readonly LevelDef[], document: Document): readonly Finding[] => {
  const found: Finding[] = [];
  if (levels.map(({ id }) => id).join(',') !== LEVELS.join(',')) {
    found.push(refuse({ allowed: LEVELS.join(', '), document, keys: ['levels'] }));
  }
  for (const [index, level] of levels.entries()) {
    const allowed = BUILT_OF.get(level.id) ?? [];
    if (level.builtOf.join(',') !== allowed.join(',')) {
      found.push(
        refuse({ allowed: allowed.join(', ') || 'nothing', document, keys: ['levels', String(index), 'built-of'] }),
      );
    }
  }
  return found;
};

/**
 * What a group is for, by what the part declares about itself in `where`: a passing notice, there for a short
 * time after something changed, stands in Feedback; Status holds what stands. A group with no such declared
 * capability is checked for its name alone, as groups.json says it in words.
 */
const PASSING = /short time/iu;

const checkCapability = (part: Part): readonly Finding[] => {
  const where = asText(asRecord(part.document.value)['where']);
  if (part.level !== 'components' || !PASSING.test(where)) {
    return part.level === 'components' && part.group === 'feedback'
      ? [
          refuse({
            allowed: 'a passing notice, there for a short time; a standing state stands in status',
            document: part.document,
            keys: ['where'],
          }),
        ]
      : [];
  }
  return part.group === 'feedback'
    ? []
    : [
        refuse({
          allowed: 'a standing state; a passing notice stands in feedback',
          document: part.document,
          keys: ['where'],
        }),
      ];
};

/** The folder it stands in is named in groups.json, and its name is no group of its level, so its address is one page alone. */
const checkPlace = (part: Part, levels: readonly LevelDef[], parts: readonly Part[]): readonly Finding[] => {
  const { document, group, level, name } = part;
  const own = levels.find((one) => one.id === level);
  if (own === undefined) {
    return [refuse({ allowed: LEVELS.join(', '), document, keys: ['$description'] })];
  }
  const found: Finding[] = [];
  if (!own.groups.some((one) => one.id === group)) {
    found.push(
      refuse({
        allowed: own.groups.map(({ id }) => id).join(', ') || 'a group of this level',
        document,
        keys: ['$description'],
      }),
    );
  }
  if (own.groups.some((one) => one.id === name)) {
    found.push(refuse({ allowed: 'no group of its level', document, keys: ['$description'] }));
  }
  found.push(...checkCapability(part));
  const base = parts.find(({ path }) => path === part.builtOn);
  if (base !== undefined && !own.builtOf.includes(base.level)) {
    found.push(
      refuse({ allowed: `built only of ${own.builtOf.join(', ') || 'nothing'}`, document, keys: ['built-on'] }),
    );
  }
  return found;
};

export { LEVELS, checkLevels, checkPlace };
