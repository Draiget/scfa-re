// The files of the foundations: the sheet of the tokens and of the typeface, and the choices, texts and
// Signs as typed values, and the samples and tokens as facts. A part of the web files, made beside them.
import type { GeneratedFile } from '#checks/generate/generated-file.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { sampleSheet, tokenFacts } from './token-facts.ts';
import { tokenSheet } from './token-sheet.ts';
import { typefaceSheet } from './typeface.ts';

interface FoundationFiles {
  readonly module: (name: string, text: string) => GeneratedFile;
  readonly sheet: (name: string, text: string) => GeneratedFile;
  readonly source: CheckedSource;
}

/** The choices and texts as typed values, so that no name of them is written a second time. */
const typedValues = ({ definitions, texts }: CheckedSource): string => {
  const choices = Object.fromEntries(definitions.choices.map(({ answers, id }) => [id, answers]));
  const words = Object.fromEntries(texts.map(({ english, name }) => [name, english]));
  return [
    `export const choices = ${JSON.stringify(choices, undefined, 2)} as const;\n`,
    `export const texts = ${JSON.stringify(words, undefined, 2)} as const;\n`,
  ].join('\n');
};

/** The signs by file and name, as paths. */
const drawnIcons = ({ icons }: CheckedSource): string => {
  const sets = Object.entries(Object.groupBy(icons, ({ set }) => set)).map(([set, own = []]) => [
    set,
    Object.fromEntries(own.map(({ areas, box, id, lines }) => [id, { areas, box, lines }])),
  ]);
  return `export const icons = ${JSON.stringify(Object.fromEntries(sets), undefined, 2)} as const;\n`;
};

/** The foundations' own files: the tokens sheet and the typeface sheet, the values and signs, the samples, the tokens. */
const foundationFiles = async ({ module, sheet, source }: FoundationFiles): Promise<readonly GeneratedFile[]> => [
  sheet('foundations/tokens', await tokenSheet(source)),
  sheet('foundations/typeface', typefaceSheet(source)),
  module('foundations/values', typedValues(source)),
  module('foundations/icons', drawnIcons(source)),
  sheet('foundations/token-samples', sampleSheet(source)),
  module('foundations/tokens', tokenFacts(source)),
];

export { foundationFiles };
