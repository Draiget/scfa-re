// What the maps can be narrowed by, in words, in the order in which it stands.
import { texts } from '#generated/foundations/values.ts';
import { PLACES, SIZES } from '#parts/components/selection/map-grid/map-choice.ts';
import { filled } from '#parts/foundations/words/words.ts';

interface Named {
  readonly label: string;
  readonly value: string;
}

const ANY = '0';

const KINDS: readonly Named[] = [
  { label: texts['menu-games/kind-all'], value: 'all' },
  { label: texts['maps/official'], value: 'official' },
  { label: texts['maps/custom'], value: 'custom' },
];

const placesNamed = (nameOf: (places: string) => string): readonly Named[] =>
  PLACES.map((value) => ({ label: value === ANY ? texts['menu-games/kind-all'] : nameOf(value), value }));

const IN_WORDS = placesNamed((places) => filled(texts['maps/with-places'], { places }));
const IN_NUMBERS = placesNamed((places) => places);

/** The numbers of places, alone where the row is short. */
const placesIn = (isLow: boolean): readonly Named[] => (isLow ? IN_NUMBERS : IN_WORDS);

/** The sizes, and which of them is in force. */
const sizesIn = (chosen: number): readonly (Named & { readonly chosen: boolean })[] =>
  SIZES.map((value) => ({
    chosen: value === String(chosen),
    label: value === ANY ? texts['maps/every-size'] : filled(texts['maps/side'], { size: value }),
    value,
  }));

export { KINDS, placesIn, sizesIn };
