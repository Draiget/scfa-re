// The one limit of a file counts characters, never lines, and its setting takes nothing but a whole number.
import { describe, expect, it } from 'vitest';
import { checkFileSizes, sizeLimitOf } from './file-size.ts';

const MOST = 9000;
const LIMIT = { characters: MOST, why: 'the page' };
const MANY_LINES = 1000;
const SHORT_LINES = 'short\n'.repeat(MANY_LINES);

const sizeFindings = (text: string): number => checkFileSizes([{ name: 'a.ts', text }], LIMIT).length;

describe('checkFileSizes', () => {
  it.each([
    ['as long as the limit', 'x'.repeat(MOST), 0],
    ['one character longer', 'x'.repeat(MOST + 1), 1],
    ['of 1000 short lines', SHORT_LINES, 0],
    ['of characters that take two units in memory', '\u{1F600}'.repeat(MOST), 0],
  ])('judges a file %s', (_name, text, count) => {
    expect(sizeFindings(text)).toBe(count);
  });

  it('counts the end of a line as one on every system', () => {
    const text = 'eight xx\n'.repeat(MANY_LINES);

    expect(sizeFindings(text.replaceAll('\n', '\r\n'))).toBe(sizeFindings(text));
    expect(sizeFindings(`${text}x`.replaceAll('\n', '\r\n'))).toBe(1);
  });
});

describe('sizeLimitOf', () => {
  it.each([
    ['a letter in the number', '{"why": "", "characters": 9o00}'],
    ['the number as text', '{"why": "", "characters": "9000"}'],
    ['a second limit', '{"why": "", "characters": 9000, "lines": 200}'],
    ['no reason', '{"characters": 9000}'],
  ])('refuses %s', (_name, text) => {
    expect(() => sizeLimitOf(text)).toThrow(/./u);
  });
});
