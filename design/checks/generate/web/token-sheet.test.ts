// A part can be given an answer of its own, as a line of the chat the colour of its player. Everything that is made from that
// Answer has to follow it there, and not stay as the whole page has it.
import { describe, expect, it } from 'vitest';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import type { Choice } from '#checks/source/definitions.ts';
import type { SourceResult } from '#checks/source/source.ts';
import { FILES, checkChange, checkWith } from '#checks/testing/planted.ts';
import { gameFiles } from '#checks/generate/game/game-files.ts';
import { blocksIn, computedAt } from './cascade.ts';
import { tokenSheet } from './token-sheet.ts';

const passed = ({ found, source }: SourceResult): CheckedSource => {
  if (source === undefined) {
    throw new Error(`the gates refuse it: ${JSON.stringify(found)}`);
  }
  return source;
};

const source = passed(checkWith(FILES));
const { definitions, values } = source;
const SHEET = await tokenSheet(source);

/** A choice of the source by its id. */
const choiceOf = (of: CheckedSource, id: string): Choice => {
  const choice = of.definitions.choices.find(({ id: own }) => own === id);
  if (choice === undefined) {
    throw new Error(`the choice ${id} is not there`);
  }
  return choice;
};

/** The number a token stands for when the figures are read as a number. */
const valueNumberOf = (of: CheckedSource, name: string, answers: Readonly<Record<string, string>>): number => {
  const value = of.values.valueOf(name, answers);
  if (value.kind !== 'number') {
    throw new Error(`${name} is no number`);
  }
  return value.number;
};

/** The number a dimension stands for: its figures, without its unit; no figures, no number. */
const numberIn = (text: string | undefined): number => {
  const [figure] = /^\s*-?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?/u.exec(text ?? '') ?? [];
  return figure === undefined ? Number.NaN : Number(figure);
};

/** The number a token is worked out to in a sheet, on a chain of elements. */
const computedNumberOf = (
  blocks: ReturnType<typeof blocksIn>,
  chain: readonly Readonly<Record<string, string>>[],
  name: string,
): number => numberIn(computedAt(blocks, chain).get(name));

/** What the blocks whose selector holds these words say. */
const saidUnder = (selector: string): string =>
  SHEET.split('}\n')
    .filter((block) => block.slice(0, block.indexOf('{')).includes(selector))
    .join('\n');

const DEPENDENT = definitions.choices.map(({ answers, id }) => {
  const names = definitions.all
    .map(({ name }) => name)
    .filter((name) => values.choicesOf(name).some((one) => one.id === id));
  return { answers, id, names: [...new Set(names)] };
});

describe('the sheet of the tokens', () => {
  it.each(DEPENDENT)('says under $id all that depends on it', ({ answers, id, names }) => {
    const forAny = saidUnder(`[data-${id}]`);

    expect(names).not.toHaveLength(0);

    for (const answer of answers) {
      const said = `${forAny}\n${saidUnder(`[data-${id}="${answer}"]`)}`;

      expect(names.filter((name) => !said.includes(`  --${name}: `))).toStrictEqual([]);
    }
  });

  it('writes a value that hangs on two choices at once, for each pair of answers', async () => {
    expect.hasAssertions();

    const both = passed(
      checkChange({
        file: 'foundations/themes/input/touch.json',
        from: '"least-control": { "$type": "dimension", "$value": { "value": 44, "unit": "px" } }',
        to: '"least-control": { "$type": "dimension", "$value": "{armour-row}" }',
      }),
    );
    const sheet = await tokenSheet(both);
    const under = (selector: string): string =>
      sheet
        .split('}\n')
        .filter((block) => block.slice(0, block.indexOf('{')).includes(selector))
        .join('\n');
    // The first faction needs no attribute, so its pair stands under the input alone.
    const rows: Readonly<Record<string, { readonly row: number; readonly selector: string }>> = {
      aeon: { row: 9, selector: '[data-faction="aeon"][data-input="touch"]' },
      cybran: { row: 7, selector: '[data-faction="cybran"][data-input="touch"]' },
      seraphim: { row: 6, selector: '[data-faction="seraphim"][data-input="touch"]' },
      uef: { row: 5, selector: '[data-input="touch"]' },
    };
    const lua = gameFiles(both)
      .map(({ text }) => text)
      .join('\n');

    for (const [faction, { row, selector }] of Object.entries(rows)) {
      const shown = under(selector);

      expect(shown).toContain('--least-control:');

      expect(
        lua
          .split('\n')
          .filter((line) => line.includes(`["${faction}/touch"]`))
          .join('\n'),
      ).toContain(`["least-control"] = ${String(row)}`);
    }
  });

  it('mixes the name in the chat from the colour of each player', () => {
    expect(saidUnder('[data-player]')).toContain(
      '--chat-line-name: color-mix(in srgb, var(--tone-white) 20%, var(--player-fill))',
    );
  });

  it('gives nested choices the value of the source, as one element and as ancestors', async () => {
    expect.hasAssertions();

    const both = passed(
      checkChange({
        file: 'foundations/themes/input/touch.json',
        from: '"least-control": { "$type": "dimension", "$value": { "value": 44, "unit": "px" } }',
        to: '"least-control": { "$type": "dimension", "$value": "{armour-row}" }',
      }),
    );
    const sheet = await tokenSheet(both);
    const blocks = blocksIn(sheet);
    const faction = choiceOf(both, 'faction');
    const input = choiceOf(both, 'input');

    for (const oneFaction of faction.answers) {
      for (const oneInput of input.answers) {
        const answers = { faction: oneFaction, input: oneInput };
        const chains: readonly (readonly Readonly<Record<string, string>>[])[] = [
          [{ 'data-faction': oneFaction, 'data-input': oneInput }],
          [{ 'data-input': oneInput }, { 'data-faction': oneFaction }],
          [{ 'data-faction': oneFaction }, { 'data-input': oneInput }],
          [{ 'data-faction': oneFaction, 'data-input': oneInput }, {}],
        ];
        for (const chain of chains) {
          expect(computedNumberOf(blocks, chain, '--least-control')).toBe(
            valueNumberOf(both, 'least-control', answers),
          );
        }
      }
    }

    expect(computedNumberOf(blocks, [{}, {}], '--least-control')).toBe(valueNumberOf(both, 'least-control', {}));
  });
});
