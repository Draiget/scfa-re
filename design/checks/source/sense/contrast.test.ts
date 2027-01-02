// Each mistake in the pairs of a sign and its ground, planted once: the gate that refuses it, its line, and the words.
import { describe, expect, it } from 'vitest';
import { FILES, checkChange, lineOf, planted } from '#checks/testing/planted.ts';
import type { Change } from '#checks/testing/planted.ts';

interface Fault extends Change {
  /** What stands on the line that is named, when that is not where the change begins. */
  readonly near?: string;
  /** The file that is named, when a rule about the changed one stands elsewhere. */
  readonly named?: string;
  readonly says: string;
}

const COLOURS = 'foundations/limits/colours.json';

const FAULTS: Readonly<Record<string, Fault>> = {
  'a sign as dark as the colour below it': {
    file: 'foundations/themes/player/red.json',
    from: '"player-sign": {\n    "$type": "color",\n    "$value": "{base-white}"',
    named: COLOURS,
    near: '"sign": ["player-sign"]',
    says: 'a contrast of 3',
    to: '"player-sign": {\n    "$type": "color",\n    "$value": "{paint-red}"',
  },
  'a sign that nobody measures': {
    file: COLOURS,
    from: '"sign": ["field-sign"]',
    named: 'components/input/field/tokens.json',
    near: '"field-sign"',
    says: 'a sign that a pair in foundations/limits/colours.json measures',
    to: '"sign": ["player-sign"]',
  },
  'writing that is measured as a sign': {
    file: COLOURS,
    from: '"text": ["player-ink"]',
    says: 'a sign; writing is measured as text',
    to: '"sign": ["player-ink"]',
  },
};

const placeOf = ({ file, from, named = file, near, to }: Fault): string => {
  const text = named === file ? planted({ file, from, to }) : FILES.find(({ name }) => name === named)?.text;
  return `${named}:${String(lineOf(text ?? '', near ?? to))}`;
};

describe('the contrast of a sign', () => {
  it.each(Object.entries(FAULTS))('refuses %s', (_name, fault) => {
    const { found, gate } = checkChange(fault);

    expect(gate).toBe('sense');
    expect(
      found.filter(({ place }) => place === placeOf(fault)).map(({ says }) => says.includes(fault.says)),
    ).toContain(true);
  });
});
