// The sign of a faction: what a screen reader says for it follows the faction.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const LABELS: Readonly<Record<string, string>> = {
  aeon: texts['factions/aeon'],
  cybran: texts['factions/cybran'],
  seraphim: texts['factions/seraphim'],
  uef: texts['factions/uef'],
};

const sample: Sample = {
  follows: ({ faction }) => ({ label: LABELS[String(faction)] ?? texts['factions/random'] }),
  given: { faction: 'uef' },
  place: 'sign',
};

export { sample };
