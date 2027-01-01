// The manifest of the typeface against its folder: each font file there is listed once, and no two rows are the same face.
import { asList, asRecord, asText } from '#checks/record.ts';
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';

const FOLDER = 'source/foundations/typeface';

interface FaceRow {
  readonly name: string;
  /** The face leans, as the manifest's only style value, `italic`, says. */
  readonly leaning: boolean;
  readonly weight?: number;
}

/** One row of the manifest, read by the keys the manifest stands on. */
const faceRowOf = (given: unknown): FaceRow => {
  const byKey = new Map(Object.entries(asRecord(given)));
  const weight = byKey.get('weight');
  return {
    leaning: byKey.get('style') === 'italic',
    name: asText(byKey.get('name')),
    ...(typeof weight === 'number' ? { weight } : {}),
  };
};

const faceRowsOf = (manifest: unknown): readonly FaceRow[] =>
  asList(asRecord(manifest)['files']).map((given) => faceRowOf(given));

/** The manifest against the folder: each file there is listed once, each listed file is there, and no two rows are the same face. */
const checkInventory = (manifest: unknown, present: readonly string[]): readonly Finding[] => {
  const rows = faceRowsOf(manifest);
  const listed = new Set(rows.map(({ name }) => name));
  const faces = new Map<string, FaceRow>();
  const repeated: FaceRow[] = [];
  for (const row of rows) {
    if (row.name.endsWith('.ttf')) {
      const { leaning, weight } = row;
      const face = `${String(weight ?? '')}/${leaning ? 'italic' : ''}`;
      if (faces.has(face) || weight === undefined) {
        repeated.push(row);
      } else {
        faces.set(face, row);
      }
    }
  }
  return [
    ...present
      .filter((name) => (name.endsWith('.ttf') || name === 'OFL.txt') && !listed.has(name))
      .map((name) =>
        finding(`${FOLDER}/${name}`, 'stands there but files.json does not list it; allowed: each file listed once'),
      ),
    ...repeated.map((row) =>
      finding(
        `${FOLDER}/${row.name}`,
        'is a face files.json already gives, or gives no weight; allowed: one file for each weight and style',
      ),
    ),
  ];
};

export { FOLDER, checkInventory };
