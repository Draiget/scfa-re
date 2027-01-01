// A rule holds in every file: the comments by which a file excuses itself are refused, whichever tool they speak to.
import { describe, expect, it } from 'vitest';
import { checkExceptions } from './exceptions.ts';

const found = (text: string): number => checkExceptions([{ name: 'ui/part.ts', text }]).length;

describe('checkExceptions', () => {
  it.each([
    '// oxlint-disable-next-line no-bitwise -- it is needed here',
    '// eslint-disable-line',
    '/* eslint-disable */',
    '/* biome-ignore lint: it is needed here */',
    '<!-- biome-ignore-all lint: it is needed here -->',
    '/* @ts-expect-error */',
    '// @ts-nocheck',
    '//@ts-ignore',
    '// biome-ignore-start format: a table',
  ])('refuses %s', (text) => {
    expect(found(`${text}\n`)).toBe(1);
    expect(found(`const a = 1;\nconst b = 2; ${text}\n`)).toBe(1);
  });

  it('lets a comment name such a word, and a test hold one between quotes', () => {
    expect(found("// Nothing says oxlint-disable here.\nconst a = '/* biome-ignore all: x */';\n")).toBe(0);
  });
});
