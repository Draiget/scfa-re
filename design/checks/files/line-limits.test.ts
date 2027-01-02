// A limit of lines is refused in every setting, whatever the linter calls it.
import { describe, expect, it } from 'vitest';
import { checkLineLimits } from './line-limits.ts';

const OFF = '{ "rules": { "eslint/max-lines": "off", "eslint/max-lines-per-function": "off" } }';

const findingsIn = (text: string): number => checkLineLimits([{ name: 'oxlint.jsonc', text }], 'oxlint.jsonc').length;

describe('checkLineLimits', () => {
  it.each([
    ['both rules off', OFF, 0],
    ['a limit set', OFF.replace('"off"', '["error", { "max": 200 }]'), 1],
    ['a limit switched on', OFF.replace('"off"', '"error"'), 1],
    ['a rule that is on by its category', '{ "rules": { "eslint/max-lines": "off" } }', 1],
    ['a rule of Biome', OFF.replace('{ "rules": {', '{ "rules": { "noExcessiveLinesPerFile": "error",'), 1],
    ['a rule named in a comment', `// "max-lines": "error"\n${OFF}`, 0],
  ])('judges %s', (_name, text, count) => {
    expect(findingsIn(text)).toBe(count);
  });
});
