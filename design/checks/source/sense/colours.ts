// Gate 4, colours of players: any two of them can be told apart.
import type { Finding } from '#checks/finding.ts';
import { asRecord, asText } from '#checks/record.ts';
import { distanceOf } from '#checks/source/colour.ts';
import type { Definitions } from '#checks/source/definitions.ts';
import { at, refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';
import { combinationsOf } from '#checks/source/values.ts';
import type { Answers, Colour, Values } from '#checks/source/values.ts';

/** Enough to tell which place is meant; a further one shows after the cure. */
const PLACES = 2;

interface Measure {
  readonly document: Document;
  readonly values: Values;
}

const colourOf = (values: Values, name: string, answers: Answers): Colour => {
  const value = values.valueOf(name, answers);
  if (value.kind !== 'colour') {
    throw new TypeError(`${name}: is no colour`);
  }
  return value.colour;
};

/** The colour whose answers are compared is there. */
const checkApartName = (document: Document, { all }: Definitions): readonly Finding[] => {
  const keys = ['apart', 'for'];
  const isThere = all.some(({ name, type }) => type === 'color' && name === at(document.value, keys));
  return isThere ? [] : [refuse({ allowed: 'the name of a colour that is there', document, keys })];
};

const checkApart = ({ document, values }: Measure): readonly Finding[] => {
  const apart = asRecord(asRecord(document.value)['apart']);
  const name = asText(apart['for']);
  const least = Number(apart['least']);
  const colours = combinationsOf(values.choicesOf(name)).map((answers) => ({
    colour: colourOf(values, name, answers),
    whose: Object.values(answers).join(' '),
  }));
  return colours.flatMap((one, index) =>
    colours.slice(index + 1).flatMap((other) => {
      const distance = distanceOf(one.colour, other.colour);
      const allowed = `players further apart; ${one.whose} and ${other.whose} have ${distance.toFixed(PLACES)}`;
      return distance < least ? [refuse({ allowed, document, keys: ['apart', 'least'] })] : [];
    }),
  );
};

export { PLACES, checkApart, checkApartName, colourOf };
export type { Measure };
