// What each token is for and what it is in the end, for whoever shows the tokens; and the sheet that gives the value of a
// Token to whatever bears its name, so that a page shows it without a style of its own.
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { isOfPart } from '#checks/source/definitions.ts';
import type { Definition } from '#checks/source/definitions.ts';
import { combinationsOf } from '#checks/source/values.ts';
import type { Answers, Colour, Shadow, Value } from '#checks/source/values.ts';
import { asRecord, asText } from '#checks/record.ts';
import { percent, variable } from './token-value.ts';

const MOST_OF_A_CHANNEL = 255;
const HEXADECIMAL = 16;
const DIGITS = 2;

const UNITS: Readonly<Record<string, string>> = { dimension: ' px', duration: ' ms' };

const hexOf = (share: number): string =>
  Math.round(share * MOST_OF_A_CHANNEL)
    .toString(HEXADECIMAL)
    .padStart(DIGITS, '0');

const colourText = ([red, green, blue, seen]: Colour): string => {
  const colour = `#${[red, green, blue].map((share) => hexOf(share)).join('')}`;
  return seen < 1 ? `${colour}, ${percent(seen)}` : colour;
};

const shadowText = ({ across, blur, colour, down, inside, spread }: Shadow): string =>
  `${inside ? 'inside ' : ''}${[across, down, blur, spread].join(' ')} ${colourText(colour)}`;

const valueText = (value: Value, unit: string): string => {
  if (value.kind === 'colour') {
    return colourText(value.colour);
  }
  if (value.kind === 'shadows') {
    return value.shadows.map((shadow) => shadowText(shadow)).join('; ');
  }
  if (value.kind === 'number') {
    return `${String(value.number)}${unit}`;
  }
  return (value.kind === 'names' ? value.names : value.numbers).join(', ');
};

interface TokenFacts {
  readonly name: string;
  readonly type: string;
  readonly says: string;
  /** The file in which it stands first, without its ending. */
  readonly file: string;
  /** What it is, for each answer to the choices on which it depends. */
  readonly values: readonly { readonly value: string; readonly when: Answers }[];
}

/** A token that two answers give has its sentence at the first of them. */
const factsOf = ([first, ...others]: readonly Definition[], { values }: CheckedSource): readonly TokenFacts[] => {
  if (first === undefined) {
    return [];
  }
  const { document, made, name, type } = first;
  const unit = UNITS[type] ?? asText(made['unit']);
  return [
    {
      file: document.name.replace(/\.json$/u, ''),
      name,
      says: [first, ...others].find(({ description }) => description !== undefined)?.description ?? '',
      type,
      values: combinationsOf(values.choicesOf(name)).map((when) => ({
        value: valueText(values.valueOf(name, when), unit),
        when,
      })),
    },
  ];
};

/** Those of the whole design; a token of one part belongs to that part. */
const sharedTokens = ({ definitions }: CheckedSource): readonly (readonly Definition[])[] => [
  ...Map.groupBy(
    definitions.all.filter((definition) => !isOfPart(definition)),
    ({ name }) => name,
  ).values(),
];

const tokenFacts = (source: CheckedSource): string => {
  const tokens = sharedTokens(source).flatMap((definitions) => factsOf(definitions, source));
  const files = Object.fromEntries(
    tokens.map(({ file }) => [file, asRecord(source.documents.get(`${file}.json`)?.value)['$description']]),
  );
  return [
    `export const tokenFiles = ${JSON.stringify(files, undefined, 2)} as const;\n`,
    `export const tokens = ${JSON.stringify(tokens, undefined, 2)} as const;\n`,
  ].join('\n');
};

const sampleSheet = (source: CheckedSource): string =>
  sharedTokens(source)
    .flatMap(([first]) => (first === undefined ? [] : [first]))
    .map(({ name, type }) => {
      const weight = type === 'fontWeight' ? `  font-weight: ${variable(name)};\n` : '';
      return `[data-token="${name}"] {\n  --sample: ${variable(name)};\n${weight}}\n`;
    })
    .join('\n');

export { sampleSheet, tokenFacts };
