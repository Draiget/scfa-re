// Gate 4, writing and signs: each can be read on what lies below it. Each pair of the limits is measured for every answer to every
// Choice that its colours depend on, and with each veil and each brightness that a state lays over it.
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord, asText } from '#checks/record.ts';
import { brighter, contrastOf, over } from '#checks/source/colour.ts';
import { isRaw } from '#checks/source/definitions.ts';
import type { Definitions } from '#checks/source/definitions.ts';
import { at, refuse } from '#checks/source/refusal.ts';
import { choicesOfAll, combinationsOf } from '#checks/source/values.ts';
import type { Answers, Colour, Values } from '#checks/source/values.ts';
import { PLACES, colourOf } from './colours.ts';
import type { Measure } from './colours.ts';

/** What a pair can name, and the type of each. */
const SIDES = new Map([
  ['sign', 'color'],
  ['text', 'color'],
  ['on', 'color'],
  ['behind', 'color'],
  ['veils', 'color'],
  ['brightness', 'number'],
  ['strength', 'number'],
]);

const WRITING = /(?:^|-)(?:text|ink)(?:-|$)/u;
const SIGN = /-sign$/u;

/** What a pair measures. A sign is larger than writing, and its least contrast is a number of its own. */
type Measured = 'sign' | 'text';

/** The colours that lie over each other where a word or a sign stands, by the names of their tokens. */
interface Layers {
  readonly text: string;
  readonly on: string;
  readonly behind?: string | undefined;
  readonly veil?: string | undefined;
  readonly brightness?: string | undefined;
  /** How much of the veil is seen, where its own colour does not say it. */
  readonly strength?: string | undefined;
}

const pairsIn = (value: unknown): readonly unknown[] => asList(at(value, ['contrast', 'pairs']));

const namesOf = (pair: unknown, side: string): readonly string[] => asList(asRecord(pair)[side]).map(String);

const measuredOf = (pair: unknown): Measured => (namesOf(pair, 'sign').length === 0 ? 'text' : 'sign');

/** With each of them, and without. */
const orNone = (names: readonly string[]): readonly (string | undefined)[] => [undefined, ...names];

const layersOf = (pair: unknown): readonly Layers[] => {
  const behind = namesOf(pair, 'behind');
  const [strength] = namesOf(pair, 'strength');
  const states = [
    ...orNone(namesOf(pair, 'veils')).map((veil) => (veil === undefined ? {} : { strength, veil })),
    ...namesOf(pair, 'brightness').map((brightness) => ({ brightness })),
  ];
  return namesOf(pair, measuredOf(pair)).flatMap((text) =>
    namesOf(pair, 'on').flatMap((on) =>
      (behind.length === 0 ? [undefined] : behind).flatMap((wall) =>
        states.map((state) => ({ behind: wall, on, text, ...state })),
      ),
    ),
  );
};

const numberOf = (values: Values, name: string | undefined, answers: Answers): number => {
  const value = name === undefined ? undefined : values.valueOf(name, answers);
  return value?.kind === 'number' ? value.number : 1;
};

const withStrength = ([red, green, blue, seen]: Colour, strength: number): Colour => [
  red,
  green,
  blue,
  seen * strength,
];

const reachedWith = (values: Values, layers: Layers, answers: Answers): number => {
  const { behind, brightness, on, strength, text, veil } = layers;
  const ground = colourOf(values, on, answers);
  const whole = behind === undefined ? ground : over(ground, colourOf(values, behind, answers));
  const thinned = numberOf(values, strength, answers);
  const below = veil === undefined ? whole : over(withStrength(colourOf(values, veil, answers), thinned), whole);
  const words = over(colourOf(values, text, answers), below);
  const by = numberOf(values, brightness, answers);
  return contrastOf(brighter(words, by), brighter(below, by));
};

const checkPairs = ({ document, values }: Measure): readonly Finding[] =>
  pairsIn(document.value).flatMap((pair, index) => {
    const measured = measuredOf(pair);
    const least = Number(at(document.value, ['contrast', measured]));
    return layersOf(pair).flatMap((layers) => {
      const names = Object.values(layers).filter((name) => name !== undefined);
      const wrong = combinationsOf(choicesOfAll(values, names)).find(
        (answers) => reachedWith(values, layers, answers) < least,
      );
      if (wrong === undefined) {
        return [];
      }
      const reached = reachedWith(values, layers, wrong).toFixed(PLACES);
      const allowed = `a contrast of ${String(least)}; ${reached} with ${JSON.stringify({ ...layers, ...wrong })}`;
      const row = namesOf(pair, measured).indexOf(layers.text);
      return [refuse({ allowed, document, keys: ['contrast', 'pairs', String(index), measured, String(row)] })];
    });
  });

/** Writing and signs that no pair measures, and writing that is measured as if it were a sign. */
const checkMeasured = ({ document }: Pick<Measure, 'document'>, definitions: Definitions): readonly Finding[] => {
  const pairs = pairsIn(document.value);
  const texts = new Set(pairs.flatMap((pair) => namesOf(pair, 'text')));
  const signs = new Set(pairs.flatMap((pair) => namesOf(pair, 'sign')));
  const colours = definitions.all.filter((one) => one.type === 'color' && !isRaw(definitions, one.name));
  const forgotten = (kind: string, names: RegExp, seen: ReadonlySet<string>): readonly Finding[] =>
    colours
      .filter(({ name }) => names.test(name) && !seen.has(name))
      .map((one) => refuse({ allowed: `${kind} that a pair in ${asText(document.name)} measures`, ...one }));
  const mistaken = pairs.flatMap((pair, index) =>
    namesOf(pair, 'sign').flatMap((name, row) =>
      WRITING.test(name)
        ? [
            refuse({
              allowed: 'a sign; writing is measured as text',
              document,
              keys: ['contrast', 'pairs', String(index), 'sign', String(row)],
            }),
          ]
        : [],
    ),
  );
  return [...forgotten('writing', WRITING, texts), ...forgotten('a sign', SIGN, signs), ...mistaken];
};

/** What a pair names is there, and every colour of writing and of a sign stands in a pair. */
const checkPairNames = ({ document }: Pick<Measure, 'document'>, definitions: Definitions): readonly Finding[] => {
  const types = new Map(definitions.all.map(({ name, type }) => [name, type]));
  const pairs = pairsIn(document.value);
  const unknown = pairs.flatMap((pair, index) =>
    [...SIDES].flatMap(([side, type]) =>
      namesOf(pair, side).flatMap((name, row) =>
        types.get(name) === type
          ? []
          : [
              refuse({
                allowed: `the name of a ${type} that is there`,
                document,
                keys: ['contrast', 'pairs', String(index), side, String(row)],
              }),
            ],
      ),
    ),
  );
  return [...unknown, ...checkMeasured({ document }, definitions)];
};

export { checkPairNames, checkPairs };
