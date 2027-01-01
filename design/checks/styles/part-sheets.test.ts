// A style sheet that forgets an answer or a state of its part, or misspells one, is refused.
import { describe, expect, it } from 'vitest';
import type { SourceFile } from '#checks/files/files.ts';
import { filesIn } from '#checks/files/files.ts';
import { FILES, ROOT, checkWith } from '#checks/testing/planted.ts';
import { SHEETS, checkPartSheets } from './part-sheets.ts';

const SHEETS_THERE = await filesIn(ROOT, [SHEETS], ['.module.css']);
const COMPONENTS_THERE = await filesIn(ROOT, [SHEETS], ['.ts', '.tsx']);
const PARTS = checkWith(FILES).source?.parts ?? [];

const sheetOf = (path: string): string => `${SHEETS}/${path}/${path.slice(path.lastIndexOf('/') + 1)}.module.css`;

/** The pressable component as it stands, planted into other files. */
const PRESSABLE_TEXT =
  COMPONENTS_THERE.find(({ name }) => name === 'web/primitives/interaction/pressable/pressable.tsx')?.text ?? '';

/** One part with states of its own, and one with answers that stands on it. */
const NAME = sheetOf('components/actions/button');
const BUTTON = PARTS.filter(({ path }) => path === 'components/actions/button');

const findingsWith = (path: string, change: (text: string) => string): readonly string[] => {
  const changed = SHEETS_THERE.filter(({ name }) => name === sheetOf(path)).map(
    ({ name, text }): SourceFile => ({ name, text: change(text) }),
  );
  return checkPartSheets(
    PARTS.filter(({ path: own }) => own === path),
    changed,
    COMPONENTS_THERE,
  ).map(({ place, says }) => `${place} ${says}`);
};

describe('checkPartSheets', () => {
  it('lets every sheet of the repository through', () => {
    expect(BUTTON).toHaveLength(1);
    expect(checkPartSheets(PARTS, SHEETS_THERE, COMPONENTS_THERE)).toStrictEqual([]);
  });

  it.each([
    ['primitives/interaction/pressable', ':hover', ':enabled'],
    ['primitives/interaction/pressable', ':hover', ':not(:hover)'],
    ['primitives/interaction/pressable', ':focus-visible', ':enabled'],
    ['primitives/interaction/pressable', ':disabled', ':enabled'],
    ['primitives/interaction/pressable', '[data-pressed]', ':enabled'],
    ['primitives/interaction/pressable', '[data-lit]', ':enabled'],
    ['components/actions/button', '[data-kind="quiet"]', ':enabled'],
    ['components/actions/button', '[data-size="wide"]', ':enabled'],
  ])('refuses the sheet of the %s with %s written as %s', (path, selector, other) => {
    expect(findingsWith(path, (text) => text.replaceAll(selector, other))).toStrictEqual([
      `${sheetOf(path)} draws no ${selector.replaceAll('"', '')}, which ${path}/${path.slice(path.lastIndexOf('/') + 1)}.json names`,
    ]);
  });

  it.each([
    [':hover', ':hovered', ':hovered'],
    [':hover', ':hover:not(:focused)', ':focused'],
    ['[data-kind="quiet"]', '[data-kind="quite"]', '[data-kind=quite]'],
    ['[data-size="wide"]', '[data-siz="wide"]', '[data-siz=wide]'],
  ])('refuses %s written as %s, for %s', (selector, misspelt, added) => {
    expect(findingsWith('components/actions/button', (text) => text.replaceAll(selector, misspelt))).toContainEqual(
      expect.stringContaining(`${added} is nothing that components/actions/button/button.json names`),
    );
  });

  it.each([
    {
      from: '.frame:enabled:hover',
      missing: ':hover',
      part: 'primitives/interaction/pressable',
      to: '.ghost:enabled:hover',
    },
    {
      from: '.frame[data-lit]',
      missing: '[data-lit]',
      part: 'primitives/interaction/pressable',
      to: '.ghost[data-lit]',
    },
    {
      from: '.frame[data-kind="quiet"]',
      missing: '[data-kind=quiet]',
      part: 'components/actions/button',
      to: '.ghost[data-kind="quiet"]',
    },
  ])('refuses the $part with $from standing on a class it never renders', ({ from, missing, part, to }) => {
    expect(findingsWith(part, (text) => text.replaceAll(from, to))).toStrictEqual([
      `${sheetOf(part)} draws no ${missing}, which ${part}/${part.slice(part.lastIndexOf('/') + 1)}.json names`,
    ]);
  });

  it.each([
    ['.frame:focus-visible', '.frame:focus-visible.ghost', ':focus-visible'],
    ['.frame:enabled:hover', '.ghost:enabled:hover', ':hover'],
  ])('refuses a state written after a class that is not rendered, %s as %s', (from, to, missing) => {
    expect(findingsWith('primitives/interaction/pressable', (text) => text.replaceAll(from, to))).toStrictEqual([
      `${sheetOf('primitives/interaction/pressable')} draws no ${missing}, which primitives/interaction/pressable/pressable.json names`,
    ]);
  });

  it('lets a state written before its class through', () => {
    expect(
      findingsWith('primitives/interaction/pressable', (text) =>
        text.replaceAll('.frame:focus-visible', ':focus-visible.frame'),
      ),
    ).toStrictEqual([]);
  });

  it('refuses a computed class outside its fixed set of names', () => {
    const component: SourceFile = {
      name: 'web/primitives/interaction/pressable/plant.tsx',
      text: `${PRESSABLE_TEXT}\nconst mood = 'frame' as const;\nexport const taken = styles[mood];\n`,
    };
    const changed = SHEETS_THERE.filter(({ name }) => name === sheetOf('primitives/interaction/pressable')).map(
      ({ name, text }): SourceFile => ({ name, text: text.replaceAll('.frame:enabled:hover', '.ghost:enabled:hover') }),
    );

    expect(
      checkPartSheets(
        PARTS.filter(({ path }) => path === 'primitives/interaction/pressable'),
        changed,
        [...COMPONENTS_THERE, component],
      ).map(({ place, says }) => `${place} ${says}`),
    ).toStrictEqual([
      `${sheetOf('primitives/interaction/pressable')} draws no :hover, which primitives/interaction/pressable/pressable.json names`,
    ]);
  });

  it('lets a computed class through when its fixed set names it, and refuses an unfixed one', () => {
    const fixed: SourceFile = {
      name: 'web/primitives/interaction/pressable/plant.tsx',
      text: `${PRESSABLE_TEXT}\ninterface Plant { readonly mood: 'ghost' }\nexport const plant = ({ mood }: Plant): string | undefined => styles[mood];\n`,
    };
    const unfixed: SourceFile = {
      name: 'web/primitives/interaction/pressable/plant.tsx',
      text: `${PRESSABLE_TEXT}\nexport const plant = (mood: string): string | undefined => styles[mood];\n`,
    };
    const changed = SHEETS_THERE.filter(({ name }) => name === sheetOf('primitives/interaction/pressable')).map(
      ({ name, text }): SourceFile => ({ name, text: text.replaceAll('.frame:enabled:hover', '.ghost:enabled:hover') }),
    );
    const own = PARTS.filter(({ path }) => path === 'primitives/interaction/pressable');

    expect(checkPartSheets(own, changed, [...COMPONENTS_THERE, fixed])).toStrictEqual([]);
    expect(checkPartSheets(own, changed, [...COMPONENTS_THERE, unfixed]).map(({ place }) => place)).toContain(
      'web/primitives/interaction/pressable/plant.tsx',
    );
  });

  it('refuses a sheet whose component file is not checked', () => {
    expect(checkPartSheets(BUTTON, SHEETS_THERE, [])).toStrictEqual([
      { place: NAME, says: 'its component file is not checked; a part is drawn by the component that renders it' },
    ]);
  });

  it('refuses a part without a sheet', () => {
    expect(checkPartSheets(BUTTON, [])).toStrictEqual([
      { place: NAME, says: 'is missing; each part is drawn by its own sheet' },
    ]);
  });
});
