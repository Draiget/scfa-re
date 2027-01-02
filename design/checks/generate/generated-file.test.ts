// A generated file that somebody changed by hand, or that is older than the source, is refused at the line that differs.
import { lstat, mkdir, mkdtemp, readFile, rm, symlink, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { describe, expect, it } from 'vitest';
import { namesIn } from '#checks/files/files.ts';
import { FILES, ROOT, checkWith } from '#checks/testing/planted.ts';
import { isGenerated } from '#checks/read-design.ts';
import { GAME_FILE, GAME_FOLDER, gameFiles } from './game/game-files.ts';
import { extraFiles, gitIn, removeOthers, staleFiles, trackedStale, writeGenerated } from './generated-file.ts';
import type { GeneratedFile } from './generated-file.ts';

const { source } = checkWith(FILES);
const WRITTEN = source === undefined ? [] : gameFiles(source);

describe('removeOthers', () => {
  it('takes away the files of a part that is gone, and no other', async () => {
    expect.hasAssertions();

    const root = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-'));
    try {
      await mkdir(path.join(root, 'web/things'), { recursive: true });
      await Promise.all(
        ['web/things/here.ts', 'web/things/gone.ts', 'beside.ts'].map(async (name) => {
          await writeFile(path.join(root, name), '');
        }),
      );
      await removeOthers(root, 'web', [{ name: 'web/things/here.ts', text: '' }]);

      await expect(namesIn(root, ['.'], ['.ts'])).resolves.toStrictEqual(['beside.ts', 'web/things/here.ts']);
    } finally {
      await rm(root, { recursive: true });
    }
  });
});

describe('staleFiles', () => {
  it('lets the files of the repository through', async () => {
    expect.hasAssertions();

    expect(WRITTEN).not.toHaveLength(0);
    await expect(staleFiles(ROOT, WRITTEN)).resolves.toStrictEqual([]);
  });

  it('refuses one that differs by a single digit', async () => {
    expect.hasAssertions();

    const other = WRITTEN.map(({ name, text }) => ({
      name,
      text: text.replace('"checksum"] = "', '"checksum"] = "0'),
    }));

    await expect(staleFiles(ROOT, other)).resolves.toStrictEqual([
      {
        place: 'generated/game/design.lua:3',
        says: 'is not what the source gives; allowed: what `npm run generate` writes',
      },
    ]);
  });

  it('refuses one that is missing', async () => {
    expect.hasAssertions();

    await expect(staleFiles(ROOT, [{ name: 'generated/game/none.lua', text: 'return {}\n' }])).resolves.toMatchObject([
      { place: 'generated/game/none.lua:1' },
    ]);
  });
});

const GAME = 'generated/game/design.lua';
const FOLDER = 'generated/game';
const EXPECTED: readonly GeneratedFile[] = [{ name: GAME, text: 'return {}\n' }];

/** A finding expected at a place, its words standing anywhere in what it says. */
const expectedAt = (place: string, says: string): { readonly place: string; readonly says: unknown } => ({
  place,
  says: expect.stringContaining(says),
});

/** Writes the plants into a folder of their own, and takes the folder away. */
const withRoot = async (
  there: Readonly<Record<string, string>>,
  ask: (root: string) => Promise<void>,
): Promise<void> => {
  const root = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-'));
  try {
    await Promise.all(
      Object.entries(there).map(async ([name, text]) => {
        const file = path.join(root, name);
        await mkdir(path.dirname(file), { recursive: true });
        await writeFile(file, text);
      }),
    );
    await ask(root);
  } finally {
    await rm(root, { recursive: true });
  }
};

describe('extraFiles', () => {
  it('lets the exact inventory stand', async () => {
    expect.hasAssertions();

    await withRoot({ [GAME]: 'return {}\n' }, async (root) => {
      await expect(staleFiles(root, EXPECTED)).resolves.toStrictEqual([]);
      await expect(extraFiles(root, [FOLDER], EXPECTED)).resolves.toStrictEqual([]);
    });
  });

  it('refuses an obsolete generated file that the freshness comparison cannot see', async () => {
    expect.hasAssertions();

    await withRoot({ [GAME]: 'return {}\n', [`${FOLDER}/obsolete.lua`]: '-- left behind\n' }, async (root) => {
      await expect(staleFiles(root, EXPECTED)).resolves.toStrictEqual([]);

      const found = await extraFiles(root, [FOLDER], EXPECTED);

      expect(found.map(({ place }) => place)).toStrictEqual([`${FOLDER}/obsolete.lua`]);
      expect(found[0]?.says).toContain('npm run generate');
    });
  });
});

describe('a link in a generated folder', () => {
  it('is inventory, and is taken away without touching what it points at', async () => {
    expect.hasAssertions();

    await withRoot({ [GAME]: 'return {}\n' }, async (root) => {
      const outside = path.join(root, 'outside');
      const link = path.join(root, FOLDER, 'link');
      await mkdir(outside, { recursive: true });
      await writeFile(path.join(outside, 'kept.ts'), 'keep\n');
      // A junction needs no privilege on Windows, where a file link does.
      await symlink(outside, link, 'junction');

      const found = await extraFiles(root, [FOLDER], EXPECTED);

      expect(found.map(({ place }) => place)).toStrictEqual([`${FOLDER}/link`]);

      await removeOthers(root, FOLDER, EXPECTED);

      await expect(readFile(path.join(outside, 'kept.ts'), 'utf8')).resolves.toBe('keep\n');
      await expect(lstat(link)).rejects.toThrow('ENOENT');
    });
  });
});

describe('a link at an expected path', () => {
  it('is refused in freshness and in writing, and its target is untouched', async () => {
    expect.hasAssertions();

    await withRoot({}, async (root) => {
      const outside = path.join(root, '..', 'outside-link-target');
      await mkdir(outside, { recursive: true });
      await writeFile(path.join(outside, 'kept.ts'), 'keep\n');
      await mkdir(path.join(root, GAME_FOLDER), { recursive: true });
      // A junction needs no privilege on Windows, where a file link does.
      await symlink(outside, path.join(root, GAME_FILE), 'junction');

      await expect(staleFiles(root, EXPECTED)).resolves.toContainEqual(expectedAt(GAME_FILE, 'no regular file'));
      await expect(writeGenerated(root, EXPECTED)).rejects.toThrow('no regular file');
      await expect(readFile(path.join(outside, 'kept.ts'), 'utf8')).resolves.toBe('keep\n');

      await rm(outside, { force: true, recursive: true });
    });
  });
});

describe('trackedStale', () => {
  it('names a stale output the repository tracks, and lets an untracked one through', async () => {
    expect.hasAssertions();

    await withRoot({}, async (root) => {
      await gitIn(root, ['init', '-q']);
      await mkdir(path.join(root, 'generated/web'), { recursive: true });
      await writeFile(path.join(root, 'generated/web/stale.ts'), 'stale\n');
      await writeFile(path.join(root, 'generated/web/untracked.ts'), 'stale\n');
      await gitIn(root, ['add', 'generated/web/stale.ts']);

      await expect(
        trackedStale(root, [
          { name: 'generated/web/stale.ts', text: 'fresh\n' },
          { name: 'generated/web/untracked.ts', text: 'fresh\n' },
        ]),
      ).resolves.toStrictEqual([expectedAt('generated/web/stale.ts:1', 'tracked')]);
      await expect(readFile(path.join(root, 'generated/web/stale.ts'), 'utf8')).resolves.toBe('stale\n');
    });
  });
});

describe('isGenerated', () => {
  it('excludes only the folders the generators own', () => {
    expect.hasAssertions();

    const names = [
      'generated/game/design.lua',
      'generated/web/tokens.css',
      'other/generated/x.ts',
      'checks/generated/x.ts',
      'package-lock.json',
    ];

    expect(names.map((name) => isGenerated(name))).toStrictEqual([true, true, false, false, true]);
  });
});
