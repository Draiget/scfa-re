// The source in memory is known by its path with slashes, on every system: an address that a Windows checkout gives is the same file.
import { describe, expect, it } from 'vitest';
import { sourceKeyOf } from './terrazzo.ts';

const READS = [
  ['file:///source/foundations/tokens/purpose/colour.json', 'foundations/tokens/purpose/colour.json'],
  ['file:///C:/source/foundations/tokens/purpose/colour.json', 'foundations/tokens/purpose/colour.json'],
  ['file:///c:/source/components/actions/button/button.json', 'components/actions/button/button.json'],
  [String.raw`file:///C:\source\foundations\tokens\purpose\colour.json`, 'foundations/tokens/purpose/colour.json'],
] as const;

describe('sourceKeyOf', () => {
  it.each(READS)('reads %s as %s', (address, key) => {
    expect(sourceKeyOf(new URL(address))).toBe(key);
  });

  it('refuses an address outside the source', () => {
    expect.hasAssertions();

    expect(() => sourceKeyOf(new URL('file:///other/x.json'))).toThrow('is no file of the source');
  });
});
