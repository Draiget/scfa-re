// A file has the same name and the same text in the checks, whichever system it lies on.
import { mkdir, mkdtemp, rm, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { describe, expect, it } from 'vitest';
import { filesIn, slashed } from './files.ts';

describe('filesIn', () => {
  it('reads lines that end as on Windows like all others, and passes over what others have written at the root', async () => {
    expect.hasAssertions();

    const root = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-'));
    try {
      await mkdir(path.join(root, 'node_modules'), { recursive: true });
      await mkdir(path.join(root, 'web/part/dist'), { recursive: true });
      await mkdir(path.join(root, 'web/part/generated'), { recursive: true });
      await writeFile(path.join(root, 'web/part.css'), '.a {\r\n}\r\n');
      await writeFile(path.join(root, 'node_modules/other.css'), '.b {}\n');
      await writeFile(path.join(root, 'web/part/dist/planted.css'), '.c {}\n');
      await writeFile(path.join(root, 'web/part/generated/planted.css'), '.d {}\n');

      await expect(filesIn(root, ['.'], ['.css'])).resolves.toStrictEqual([
        { name: 'web/part.css', text: '.a {\n}\n' },
        { name: 'web/part/dist/planted.css', text: '.c {}\n' },
        { name: 'web/part/generated/planted.css', text: '.d {}\n' },
      ]);
    } finally {
      await rm(root, { recursive: true });
    }
  });

  it('names a file with slashes on every system', () => {
    expect(slashed(String.raw`web\part.css`, '\\')).toBe('web/part.css');
    expect(slashed('web/part.css', '/')).toBe('web/part.css');
  });
});
