// Writes plain data as Lua: numbers, strings, truth values and tables, nothing that runs.
interface PlainTable {
  readonly [key: string]: Plain;
}

type Plain = boolean | number | string | PlainTable | readonly Plain[];

const isList = (value: Plain): value is readonly Plain[] => Array.isArray(value);

const isTable = (value: Plain): value is PlainTable => typeof value === 'object' && !isList(value);

/** Longer tables stand on several lines, so that a change shows in its own line. */
const MOST_ON_A_LINE = 100;

/** Always between quotes: a bare name would be refused if Lua, or the game's own, has it as a word of the language. */
const keyOf = (key: string): string => `[${JSON.stringify(key)}]`;

const inLua = (value: Plain, indent = ''): string => {
  if (typeof value !== 'object') {
    const text = JSON.stringify(value);
    if (text.includes(String.raw`\u`)) {
      throw new Error(`${text}: Lua has no word for this sign`);
    }
    return text;
  }
  const entries = isList(value)
    ? value.map((one) => inLua(one, `${indent}  `))
    : Object.entries(value).map(([key, one]) => `${keyOf(key)} = ${inLua(one, `${indent}  `)}`);
  const line = `{ ${entries.join(', ')} }`;
  if (entries.length === 0) {
    return '{}';
  }
  return indent.length + line.length <= MOST_ON_A_LINE && !line.includes('\n')
    ? line
    : `{\n${entries.map((entry) => `${indent}  ${entry},\n`).join('')}${indent}}`;
};

export { inLua, isList, isTable };
export type { Plain, PlainTable };
