// Reads values whose form a schema has proven already, or whose form is asked for here.
type UnknownRecord = Readonly<Record<string, unknown>>;

const isRecord = (value: unknown): value is UnknownRecord =>
  typeof value === 'object' && value !== null && !Array.isArray(value);

const NOTHING: UnknownRecord = {};

const asRecord = (value: unknown): UnknownRecord => (isRecord(value) ? value : NOTHING);

const asList = (value: unknown): readonly unknown[] => (Array.isArray(value) ? value : []);

const asText = (value: unknown): string => (typeof value === 'string' ? value : '');

export { asList, asRecord, asText, isRecord };
export type { UnknownRecord };
