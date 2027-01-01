// A part takes tokens by what they are for and its own tokens, never the raw palette. Planted: a part token made
// Straight from a palette colour.
import { describe, expect, it } from 'vitest';
import { filesIn } from '#checks/files/files.ts';
import type { SourceFile } from '#checks/files/files.ts';
import { FILES, ROOT, checkWith } from '#checks/testing/planted.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { checkTokenUse, checkUses } from './uses.ts';

const BUTTON_TOKENS = 'components/actions/button/button-main.json';

/** The source of a check that let it through; a refused source is no source to judge uses by. */
const sourceOf = (result: { readonly source?: CheckedSource }): CheckedSource => {
  if (result.source === undefined) {
    throw new Error('the source is refused before uses');
  }
  return result.source;
};

/** A finding expected where its place is matched, its words standing anywhere in what it says. */
const expectedAt = (place: unknown, says: string): { readonly place: unknown; readonly says: unknown } => ({
  place,
  says: expect.stringContaining(says),
});

const planted = (): readonly { name: string; text: string }[] =>
  FILES.map((file) =>
    file.name === BUTTON_TOKENS ? { ...file, text: file.text.replace('{tone-steel}', '{base-steel}') } : file,
  );

describe('checkTokenUse', () => {
  it('lets the source as it stands take no palette token in a part', () => {
    const source = sourceOf(checkWith(FILES));

    expect(checkTokenUse(source)).toStrictEqual([]);
  });

  it('refuses a part token made straight from the palette', () => {
    const source = sourceOf(checkWith(planted()));

    expect(checkTokenUse(source)).toContainEqual(
      expectedAt(expect.stringMatching(/^components\/actions\/button\/button-main\.json:\d+$/u), 'not the palette'),
    );
  });
});

describe('checkUses against the drawing', async () => {
  const WEB = await filesIn(ROOT, ['web', 'preview'], ['.ts', '.tsx']);
  const { source } = checkWith(FILES);
  if (source === undefined) {
    throw new Error('the source is refused before uses');
  }
  const buttonText = WEB.find(({ name }) => name === 'web/components/actions/button/button.tsx')?.text ?? '';
  const withButton = (text: string): readonly SourceFile[] =>
    WEB.map((file) => (file.name === 'web/components/actions/button/button.tsx' ? { ...file, text } : file));

  it('refuses a taking the source does not name in made-of, by any spelling', () => {
    expect.hasAssertions();

    const plantedText = `${buttonText}\nimport { tick } from '../../selection/tick/tick.tsx';\nexport const taken = tick;\n`;
    const found = checkUses(source, new Set(), withButton(plantedText));

    expect(found).toContainEqual(
      expectedAt(
        expect.stringMatching(/^web\/components\/actions\/button\/button\.tsx:\d+$/u),
        'components/selection/tick',
      ),
    );
  });

  it('refuses a part of made-of that the drawing no longer takes', () => {
    expect.hasAssertions();

    const found = checkUses(source, new Set(), withButton('export const taken = 1;\n'));

    expect(found.map(({ says }) => says)).toContainEqual(expect.stringContaining('as made-of names it'));
  });

  it('refuses a part that takes from the catalogue, and the preview taking from the kit, by their resolved paths', () => {
    expect.hasAssertions();

    const files: readonly SourceFile[] = [
      ...WEB,
      {
        name: 'web/components/actions/button/plant.tsx',
        text: "import { sample } from '#catalogue/sample.ts';\nexport const taken = sample;\n",
      },
      {
        name: 'preview/plant.ts',
        text: "import { Button } from '#parts/components/actions/button/button.tsx';\nexport const taken = Button;\n",
      },
      {
        name: 'web/components/actions/button/relative.tsx',
        text: "import { sample } from '../../../catalogue/sample.ts';\nexport const taken = sample;\n",
      },
    ];
    const found = checkUses(source, new Set(), files);

    expect(found).toContainEqual(
      expectedAt('web/components/actions/button/plant.tsx:1', 'resolves to web/catalogue/sample.ts'),
    );
    expect(found).toContainEqual(
      expectedAt('web/components/actions/button/relative.tsx:1', 'resolves to web/catalogue/sample.ts'),
    );
    expect(found).toContainEqual(
      expectedAt('preview/plant.ts:1', 'resolves to web/components/actions/button/button.tsx'),
    );
  });
});
