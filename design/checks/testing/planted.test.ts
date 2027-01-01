// A replaced file keeps its place, so that a planted edit is judged as that edit alone, and an identical replacement as no change.
import { describe, expect, it } from 'vitest';
import { FILES, checkChange, checkWith, withText } from './planted.ts';

describe('withText', () => {
  it('keeps every file in its place', () => {
    expect.hasAssertions();

    const names = FILES.map(({ name }) => name);

    for (const { name, text } of FILES) {
      expect(withText(name, text).map((one) => one.name)).toStrictEqual(names);
    }
  });

  it.each(FILES.slice(0, 1))('judges an identical replacement of $name as no change', (file) => {
    expect.hasAssertions();

    const [line = ''] = file.text.split('\n');
    const before = checkWith(FILES);
    const after = checkChange({ file: file.name, from: line, to: line });

    expect(after.found).toStrictEqual(before.found);
    expect(after.source?.digest).toBe(before.source?.digest);
  });
});
