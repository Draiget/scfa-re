// What a gate says about a place that it refuses: file, line, field, what stands there and what is allowed.
import type { Finding } from '#checks/finding.ts';
import type { Document } from './text.ts';

interface Refusal {
  readonly document: Document;
  /** The keys that lead to the place, from the top of the file. */
  readonly keys: readonly string[];
  readonly allowed: string;
}

/** Longer values are cut, so that a finding stays one line. */
const MOST_SHOWN = 60;

const at = (value: unknown, keys: readonly string[]): unknown => {
  let found: unknown = value;
  for (const key of keys) {
    found = typeof found === 'object' && found !== null ? Reflect.get(found, key) : undefined;
  }
  return found;
};

const shown = (value: unknown): string => {
  const text = value === undefined ? 'nothing' : JSON.stringify(value);
  return text.length > MOST_SHOWN ? `${text.slice(0, MOST_SHOWN)}...` : text;
};

const refuse = ({ document, keys, allowed }: Refusal): Finding => ({
  place: `${document.name}:${String(document.lineOf(keys))}`,
  says: `${keys.join(' > ') || 'the file'}: ${shown(at(document.value, keys))} stands there; allowed: ${allowed}`,
});

export { at, refuse };
export type { Refusal };
