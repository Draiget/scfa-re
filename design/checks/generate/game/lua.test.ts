// Lua reads every key as the word that stands in the source, also one that is a word of its own language.
import { describe, expect, it } from 'vitest';
import { checksumOf } from './checksum.ts';
import { inLua } from './lua.ts';

describe('inLua', () => {
  it.each(['repeat', 'nil', 'break', 'continue', 'taken-when', 'plain', '1'])(
    'puts the key %s between quotes',
    (key) => {
      expect(inLua({ [key]: true })).toBe(`{ ["${key}"] = true }`);
    },
  );
});

describe('checksumOf', () => {
  it('says a number by its bits, not by four decimal places', () => {
    expect.hasAssertions();

    expect(checksumOf({ value: 1.00001 })).not.toBe(checksumOf({ value: 1.00002 }));
    expect(checksumOf({ value: -0 })).toBe(checksumOf({ value: 0 }));
  });

  it('says a number as Lua holds it, in 32 bits', () => {
    expect.hasAssertions();

    const tenth = 0.1;

    expect(checksumOf({ value: tenth })).toBe(checksumOf({ value: Math.fround(tenth) }));
  });

  it('says an empty table with a line of its own', () => {
    expect.hasAssertions();

    expect(checksumOf({ value: {} })).not.toBe(checksumOf({}));
    expect(checksumOf({ value: {} })).not.toBe(checksumOf({ value: { inner: 1 } }));
  });

  it('says the kind beside the value', () => {
    expect.hasAssertions();

    expect(checksumOf({ value: true })).not.toBe(checksumOf({ value: 'true' }));
    expect(checksumOf({ value: 1 })).not.toBe(checksumOf({ value: '1' }));
  });

  it('says each value as its line in the order of the keys', () => {
    expect.hasAssertions();

    // The checksum of the lines /"left"={} and /"right"/1=n:3f800000 and /"right"/2=s:"x", worked out over those lines.
    expect(checksumOf({ left: {}, right: [1, 'x'] })).toBe('ecfa9a601d682f69');
  });
});
