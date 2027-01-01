// The name of the typeface stands beside its files and in the token that the sheets take it from. With two names the
// Browser would draw the words in another typeface and say nothing.
import type { Finding } from '#checks/finding.ts';
import { at, refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';

const checkFamily = (documents: ReadonlyMap<string, Document>): readonly Finding[] => {
  const manifest = documents.get('foundations/typeface/files.json');
  const names = at(documents.get('foundations/typeface/type.json')?.value, ['font-face', '$value']);
  const named: unknown = Array.isArray(names) ? names[0] : names;
  return manifest === undefined || at(manifest.value, ['family']) === named
    ? []
    : [refuse({ allowed: `${String(named)}, as font-face in type.json says`, document: manifest, keys: ['family'] })];
};

export { checkFamily };
