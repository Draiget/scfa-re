// Gate 4, sense: whether the names lead somewhere, and whether what they lead to can be seen and told apart. The names
// Come first, as the values are worked out along them.
import type { Finding } from '#checks/finding.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import type { Document } from '#checks/source/text.ts';
import { checkChoices } from './choices.ts';
import { checkFamily } from './family.ts';
import { checkApart, checkApartName } from './colours.ts';
import { checkPairNames, checkPairs } from './contrast.ts';
import { checkDevices } from './devices.ts';
import { checkPages } from './pages.ts';
import { checkGroups, checkPart } from './parts.ts';
import { checkTokenReferences } from './references.ts';
import { checkScaleNames, checkScales } from './scales.ts';
import { checkIcons } from '#checks/source/icons.ts';
import { checkTexts } from '#checks/source/texts.ts';

const COLOURS = 'foundations/limits/colours.json';
const GROUPS = 'groups.json';
const SCALES = 'foundations/limits/scales.json';

const checkSense = ({
  definitions,
  documents,
  icons,
  levels,
  pages,
  parts,
  screens,
  texts,
  values,
}: CheckedSource): readonly Finding[] => {
  const need = (name: string): Document => {
    const document = documents.get(name);
    if (document === undefined) {
      throw new Error(`${name}: is missing`);
    }
    return document;
  };
  const colours = need(COLOURS);
  const scales = need(SCALES);
  const known = { levels, parts, texts: new Set(texts.map(({ name }) => name)) };
  const names = [
    ...checkChoices(definitions),
    ...checkFamily(documents),
    ...checkTokenReferences(definitions),
    ...checkGroups(levels, parts, need(GROUPS)),
    ...checkPages(pages, { parts: new Set(parts.map(({ path }) => path)), texts: known.texts }),
    ...parts.flatMap((part) => checkPart(part, known)),
    ...checkPairNames({ document: colours }, definitions),
    ...checkApartName(colours, definitions),
    ...checkScaleNames(scales, definitions),
    ...checkIcons(icons, definitions.choices),
    ...checkTexts(texts),
    ...checkDevices(documents, { entry: definitions.entry, screens }),
  ];
  if (names.length > 0) {
    return names;
  }
  const measure = { document: colours, values };
  return [...checkScales(scales, values), ...checkPairs(measure), ...checkApart(measure)];
};

export { COLOURS, SCALES, checkSense };
