// A configured path that matches no file governs nothing: the style sheet allowance that named a folder the move
// Left behind is refused here, at the setting that names it.
import { describe, expect, it } from 'vitest';
import { checkConfiguredPaths } from './paths.ts';

const biomeWith = (pattern: string): string =>
  JSON.stringify({
    files: { includes: ['**'] },
    overrides: [{ includes: [pattern], linter: { rules: {} } }],
  });

describe('checkConfiguredPaths', () => {
  it('lets the patterns of the settings through when files stand under them', async () => {
    expect.hasAssertions();

    const texts = new Map([['biome.jsonc', biomeWith('web/**/*.css')]]);

    await expect(
      checkConfiguredPaths('/nowhere', ['web/components/part/part.module.css'], texts),
    ).resolves.toStrictEqual([]);
  });

  it('refuses a pattern of a folder that is not there, naming the setting', async () => {
    expect.hasAssertions();

    const texts = new Map([['biome.jsonc', biomeWith('gone/**/*.css')]]);

    await expect(checkConfiguredPaths('/nowhere', ['web/part.module.css'], texts)).resolves.toStrictEqual([
      {
        place: 'biome.jsonc',
        says: '"gone/**/*.css" matches no file; allowed: a pattern that stands for files that are there',
      },
    ]);
  });

  it('refuses the old folder of the style sheets', async () => {
    expect.hasAssertions();

    const texts = new Map([['biome.jsonc', biomeWith('ui/**/*.css')]]);

    await expect(
      checkConfiguredPaths('/nowhere', ['web/components/actions/button/button.module.css'], texts),
    ).resolves.toHaveLength(1);
  });
});
