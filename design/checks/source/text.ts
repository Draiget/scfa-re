// Gate 1, the text: UTF-8, valid JSON, no key twice. A reader of JSON keeps the last of two equal keys and says nothing.
// Biome refuses such a key as well, in every JSON file; here it is refused because a generator reads without Biome.
import { parse } from '@humanwhocodes/momoa';
import { isRecord } from '#checks/record.ts';
import type { SourceFile } from '#checks/files/files.ts';
import type { Finding } from '#checks/finding.ts';

interface Document {
  readonly name: string;
  readonly value: unknown;
  /** The line of a place; that of the nearest place around it when there is none. */
  readonly lineOf: (keys: readonly string[]) => number;
}

interface TextResult {
  readonly document?: Document;
  readonly found: readonly Finding[];
}

type Value = ReturnType<typeof parse>['body'];

/** One key or element of a file, by the keys that lead to it. */
interface Spot {
  readonly keys: readonly string[];
  readonly line: number;
}

const idOf = (keys: readonly string[]): string => JSON.stringify(keys);

const nameOf = (member: Extract<Value, { type: 'Object' }>['members'][number]): string =>
  member.name.type === 'String' ? member.name.value : member.name.name;

const spotsIn = (node: Value, keys: readonly string[]): readonly Spot[] => {
  if (node.type === 'Array') {
    return node.elements.flatMap(({ loc, value }, index) => {
      const inside = [...keys, String(index)];
      return [{ keys: inside, line: loc.start.line }, ...spotsIn(value, inside)];
    });
  }
  if (node.type === 'Object') {
    return node.members.flatMap((member) => {
      const inside = [...keys, nameOf(member)];
      return [{ keys: inside, line: member.loc.start.line }, ...spotsIn(member.value, inside)];
    });
  }
  return [];
};

/** The spots whose keys stood in the file before; what lies inside one of them is not named again. */
const secondOnes = (spots: readonly Spot[]): readonly Spot[] => {
  const seen = new Set<string>();
  const second = new Set<string>();
  return spots.filter(({ keys }) => {
    const id = idOf(keys);
    const inside = second.has(idOf(keys.slice(0, -1)));
    const again = seen.has(id);
    seen.add(id);
    if (again) {
      second.add(id);
    }
    return again && !inside;
  });
};

const lineIn =
  (lines: ReadonlyMap<string, number>) =>
  (keys: readonly string[]): number => {
    for (let count = keys.length; count > 0; count -= 1) {
      const line = lines.get(idOf(keys.slice(0, count)));
      if (line !== undefined) {
        return line;
      }
    }
    return 1;
  };

const messageOf = (error: unknown): string => (error instanceof Error ? error.message : String(error));

const lineOfError = (error: unknown): number =>
  isRecord(error) && typeof error['line'] === 'number' ? error['line'] : 1;

/** Takes a file as it lies on the disk. */
const readDocument = ({ name, text }: SourceFile): TextResult => {
  if (text.includes('\u{FFFD}')) {
    return { found: [{ place: name, says: 'holds bytes that are no UTF-8; allowed: UTF-8 alone' }] };
  }
  try {
    const { body } = parse(text, { mode: 'json' });
    const spots = spotsIn(body, []);
    const lines = new Map(spots.map(({ keys, line }) => [idOf(keys), line]));
    const value: unknown = JSON.parse(text);
    return {
      document: { lineOf: lineIn(lines), name, value },
      found: secondOnes(spots).map(({ keys, line }) => ({
        place: `${name}:${String(line)}`,
        says: `${keys.join(' > ')}: the key stands here a second time; allowed: each key once`,
      })),
    };
  } catch (error) {
    return {
      found: [
        {
          place: `${name}:${String(lineOfError(error))}`,
          says: `is no JSON: ${messageOf(error)}; allowed: JSON alone`,
        },
      ],
    };
  }
};

export { readDocument };
export type { Document };
