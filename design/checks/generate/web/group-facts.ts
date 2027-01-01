// The levels and groups of the structure, as the web takes them: the same ids that every element names.
import type { LevelDef } from '#checks/source/groups.ts';

const groupsFacts = (levels: readonly LevelDef[]): string => {
  const facts = levels.map((level) => ({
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
  }));
  return `export const levels = ${JSON.stringify(facts, undefined, 2)} as const;\n`;
};

export { groupsFacts };
