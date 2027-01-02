// A name of the source is shown as words.
import { describe, expect, it } from 'vitest';
import { nameInWords } from './name-in-words.ts';

describe('a name of the source', () => {
  it.each([
    ['lost-connection', 'Lost connection'],
    ['host', 'Host'],
    ['', ''],
  ])('"%s" is read as "%s"', (name, words) => {
    expect(nameInWords(name)).toBe(words);
  });
});
