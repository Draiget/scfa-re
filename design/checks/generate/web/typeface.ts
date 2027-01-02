// The faces of the typeface: one @font-face for each file that files.json gives a weight, from the whole TTF files in
// Source/foundations/typeface/. A browser that finds no file for a weight takes another one without a word.
import { asList, asRecord, asText } from '#checks/record.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';

const FACE = 'font-face';
/** From generated/web/foundations/, where the sheet lies, to source/foundations/typeface/. */
const FILES = '../../../source/foundations/typeface';

const typefaceSheet = (source: CheckedSource): string => {
  const face = source.values.valueOf(FACE, {});
  if (face.kind !== 'names') {
    throw new Error(`${FACE} is no list of names`);
  }
  const [name = ''] = face.names;
  const manifest = asRecord(source.documents.get('foundations/typeface/files.json')?.value);
  return asList(manifest['files'])
    .map((given) => {
      const byKey = new Map(Object.entries(asRecord(given)));
      const weight = byKey.get('weight');
      return typeof weight === 'number'
        ? `@font-face {\n  font-family: "${name}";\n  font-weight: ${String(weight)};${byKey.get('style') === 'italic' ? '\n  font-style: italic;' : ''}\n  src: url("${FILES}/${asText(byKey.get('name'))}") format("truetype");\n}\n`
        : undefined;
    })
    .filter((one) => one !== undefined)
    .join('\n');
};

export { typefaceSheet };
