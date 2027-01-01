// What a part is built of comes from its code: a value import from another part, in .ts or .tsx; a type alone draws nothing.
import { describe, expect, it } from 'vitest';
import type { SourceFile } from '#checks/files/files.ts';
import { FILES, checkWith } from '#checks/testing/planted.ts';
import type { Part } from '#checks/source/parts.ts';
import { usesOf } from './part-uses.ts';

/** The button part of the source as it stands. */
const buttonPart = (): Part => {
  const button = checkWith(FILES).source?.parts.find(({ path }) => path === 'components/actions/button');
  if (button === undefined) {
    throw new Error('button is missing');
  }
  return button;
};

const BUTTON = buttonPart();

const file = (name: string, text: string): SourceFile => ({ name, text });

describe('usesOf', () => {
  it('takes a value import from a .ts file as well as a .tsx one', () => {
    const files = [
      file(
        'web/components/actions/button/from-ts.ts',
        "import { tick } from '#parts/components/selection/tick/tick.tsx';\nexport const taken = tick;\n",
      ),
      file(
        'web/components/actions/button/from-tsx.tsx',
        "import { icon } from '#parts/primitives/graphics/icon/icon.tsx';\nexport const takenToo = icon;\n",
      ),
    ];

    expect(usesOf([BUTTON], files).get(BUTTON.path)).toStrictEqual([
      'components/selection/tick',
      'primitives/graphics/icon',
    ]);
  });

  it('ignores an import of a type alone, whole or by the name', () => {
    const files = [
      file(
        'web/components/actions/button/types.tsx',
        [
          "import type { tick } from '#parts/components/selection/tick/tick.tsx';",
          "import { type icon } from '#parts/primitives/graphics/icon/icon.tsx';",
          'export type Taken = unknown;',
        ].join('\n'),
      ),
    ];

    expect(usesOf([BUTTON], files).get(BUTTON.path)).toStrictEqual([]);
  });

  it('takes an import that mixes a type with a value', () => {
    const files = [
      file(
        'web/components/actions/button/mixed.tsx',
        "import { type icon, tick } from '#parts/components/selection/tick/tick.tsx';\nexport const taken = tick;\n",
      ),
    ];

    expect(usesOf([BUTTON], files).get(BUTTON.path)).toStrictEqual(['components/selection/tick']);
  });

  it('takes a part by a relative path, by a re-export, and through a file that passes one on', () => {
    const tick = 'components/selection/tick';
    const cases: readonly (readonly { name: string; text: string }[])[] = [
      [
        file(
          'web/components/actions/button/plant.tsx',
          "import { tick } from '../../selection/tick/tick.tsx';\nexport const taken = tick;\n",
        ),
      ],
      [
        file(
          'web/components/actions/button/plant.tsx',
          "export { tick } from '#parts/components/selection/tick/tick.tsx';\n",
        ),
      ],
      [
        file(
          'web/components/actions/button/plant.tsx',
          "import { tick } from '../../selection/barrel.ts';\nexport const taken = tick;\n",
        ),
        file(
          'web/components/selection/barrel.ts',
          "export { tick } from '#parts/components/selection/tick/tick.tsx';\n",
        ),
      ],
    ];

    for (const files of cases) {
      expect(usesOf([BUTTON], files).get(BUTTON.path)).toStrictEqual([tick]);
    }
  });

  it('takes a part by an import written in parentheses', () => {
    const files = [
      file(
        'web/components/actions/button/plant.tsx',
        "export const taken = import('#parts/components/selection/tick/tick.tsx');\n",
      ),
    ];

    expect(usesOf([BUTTON], files).get(BUTTON.path)).toStrictEqual(['components/selection/tick']);
  });
});
