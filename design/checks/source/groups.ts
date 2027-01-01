// The levels and groups of the structure, as the file groups.json says them, in their order.
import { asList, asRecord, asText } from '#checks/record.ts';
import type { Document } from './text.ts';

interface GroupDef {
  readonly id: string;
  readonly name: string;
  /** What its members have in common. */
  readonly common: string;
  /** When to add one there. */
  readonly addWhen: string;
  /** What belongs to a neighbour instead. */
  readonly instead: string;
}

interface LevelDef {
  readonly id: string;
  readonly name: string;
  /** What stands at this level. */
  readonly says: string;
  /** The one question that decides this level. */
  readonly question: string;
  /** The levels it may be built of, in the order of the levels. */
  readonly builtOf: readonly string[];
  readonly groups: readonly GroupDef[];
}

const FILE = 'groups.json';

/** The levels in their order; empty when the file is missing, which the form gate refuses first. */
const levelsIn = (documents: ReadonlyMap<string, Document>): readonly LevelDef[] =>
  asList(asRecord(documents.get(FILE)?.value)['levels']).map((given) => {
    const level = asRecord(given);
    return {
      builtOf: asList(level['built-of']).map(String),
      groups: asList(level['groups']).map((one) => {
        const group = asRecord(one);
        return {
          addWhen: asText(group['add-when']),
          common: asText(group['common']),
          id: asText(group['id']),
          instead: asText(group['instead']),
          name: asText(group['name']),
        };
      }),
      id: asText(level['id']),
      name: asText(level['name']),
      question: asText(level['question']),
      says: asText(level['says']),
    };
  });

export { FILE, levelsIn };
export type { GroupDef, LevelDef };
