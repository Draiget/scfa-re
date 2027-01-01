// What the check of the style sheets has to know of the tokens: the type of each custom property.
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { asList, asRecord, asText } from '#checks/record.ts';
import { ENTRY, EXTENSION, isRaw } from '#checks/source/definitions.ts';

/** Stands in place of the type of a raw value, which no style sheet may name. */
const RAW = 'raw';

type TokenTypes = ReadonlyMap<string, string>;

const tokenTypesOf = ({ definitions, documents }: CheckedSource): TokenTypes => {
  const entry = asRecord(documents.get(ENTRY)?.value);
  const { insets } = asRecord(asRecord(entry['$extensions'])[EXTENSION]);
  return new Map([
    ...definitions.all.map(({ name, type }) => [`--${name}`, isRaw(definitions, name) ? RAW : type] as const),
    ...asList(asRecord(insets)['sides']).map((side) => [`--inset-${asText(side)}`, 'dimension'] as const),
  ]);
};

export { RAW, tokenTypesOf };
export type { TokenTypes };
