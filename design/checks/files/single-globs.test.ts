// A glob is for many files; one file is imported, so that the build stops where it is missing.
import { describe, expect, it } from 'vitest';
import { checkSingleGlobs } from './single-globs.ts';

const findingsIn = (text: string): number => checkSingleGlobs([{ name: 'web/battle.tsx', text }]).length;

describe('checkSingleGlobs', () => {
  it.each([
    ['one file', "import.meta.glob<string>('../battle.jpg', { eager: true })", 1],
    ['one file on a line of its own', "import.meta.glob(\n  '../battle.jpg',\n)", 1],
    ['one file with a longer type', "import.meta.glob<{ readonly sample: Sample }>('./sample.tsx')", 1],
    ['one file beside many', "import.meta.glob(['./maps/*.avif', './battle.jpg'])", 1],
    ['all files of a folder', "import.meta.glob<string>('./maps/*.avif', { query: '?url' })", 0],
    ['some named folders', "import.meta.glob('./{menu,rooms}/sample.tsx')", 0],
    ['an import', "import battle from '../battle.jpg';", 0],
  ])('judges %s', (_name, text, count) => {
    expect(findingsIn(text)).toBe(count);
  });
});
