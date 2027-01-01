// Every file below the source has a kind: a document of the source, a map, or a file of the typeface.
import { describe, expect, it } from 'vitest';
import { FILES, checkWith } from '#checks/testing/planted.ts';

describe('the inventory of the source', () => {
  it('refuse a file below the source that is no document', () => {
    const { found, gate } = checkWith([
      ...FILES,
      { name: 'layouts/frame/frame.ts', text: 'export const frame = 1;\n' },
    ]);

    expect(gate).toBe('form');
    expect(found.map(({ place }) => place)).toContain('layouts/frame/frame.ts');
  });
});
