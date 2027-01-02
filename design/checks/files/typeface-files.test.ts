// The typeface files as they stand: each listed file is there, and each draws the letters of the words and of the
// Fixed line. Planted: a file that is not there, and the old cut file in place of a whole one.
import { readFile } from 'node:fs/promises';
import path from 'node:path';
import { describe, expect, it } from 'vitest';
import { asList, asRecord, asText } from '#checks/record.ts';
import { checkForms } from './forms.ts';
import { FIXED_LINE, checkFonts, checkFontsIn } from './typeface-files.ts';

const FOLDER = path.join(process.cwd(), 'source/foundations/typeface');
const BOLD = 'Exo2-Bold.ttf';

/** How long the cut file is, past the four letters of its header. */
const CUT_LENGTH = 2000;

interface ManifestRow {
  readonly name: string;
}

interface Manifest {
  files: ManifestRow[];
}

/** The manifest read as the rows the checks read from it. */
const manifestFrom = (value: unknown): Manifest => ({
  files: asList(asRecord(value)['files']).map((given) => {
    const row = asRecord(given);
    return { name: asText(row['name']) };
  }),
});

const manifestText = await readFile(path.join(FOLDER, 'files.json'), 'utf8');
const MANIFEST: Manifest = manifestFrom(JSON.parse(manifestText));

const bytesOf = async (name: string): Promise<Uint8Array> => await readFile(path.join(FOLDER, name));

/** The files as they stand, with the bold file replaced by the bytes given. */
const withBold = async (bytes: Readonly<Uint8Array>): Promise<ReadonlyMap<string, Readonly<Uint8Array>>> => {
  const [semi, italic, licence] = await Promise.all([
    bytesOf('Exo2-SemiBold.ttf'),
    bytesOf('Exo2-SemiBoldItalic.ttf'),
    bytesOf('OFL.txt'),
  ]);
  return new Map<string, Readonly<Uint8Array>>([
    ['Exo2-SemiBold.ttf', semi],
    ['Exo2-SemiBoldItalic.ttf', italic],
    [BOLD, bytes],
    ['OFL.txt', licence],
  ]);
};

/** The files as they stand, without the bold one. */
const withoutBold = async (): Promise<ReadonlyMap<string, Readonly<Uint8Array>>> => {
  const bytes = new Map(await withBold(await bytesOf(BOLD)));
  bytes.delete(BOLD);
  return bytes;
};

/** The old cut file: the letters of its header over nothing else. */
const cutFile = (): Uint8Array => {
  const cut = new Uint8Array(CUT_LENGTH);
  cut.set(new TextEncoder().encode('wOF2'));
  return cut;
};

/** A finding expected at a place, its words standing anywhere in what the finding says. */
const expectedAt = (place: string, says: string): { readonly place: string; readonly says: unknown } => ({
  place,
  says: expect.stringContaining(says),
});

describe('checkFonts', () => {
  it('lets the files as they stand pass', async () => {
    expect.hasAssertions();

    const found = await checkFontsIn(process.cwd());

    expect(found).toStrictEqual([]);
  });

  it('refuses a file that is not there', async () => {
    expect.hasAssertions();

    const bytes = await withoutBold();
    const found = checkFonts({ bytesOf: bytes, letters: new Set(FIXED_LINE), manifest: MANIFEST });

    expect(found).toContainEqual(expectedAt(`source/foundations/typeface/${BOLD}`, 'is not there'));
  });

  it('refuses the old cut file in place of a whole one', async () => {
    expect.hasAssertions();

    const bytes = await withBold(cutFile());
    const found = checkFonts({ bytesOf: bytes, letters: new Set(FIXED_LINE), manifest: MANIFEST });

    expect(found).toContainEqual(expectedAt(`source/foundations/typeface/${BOLD}`, 'is no TrueType file'));
  });

  it('refuses a letter with no drawing', async () => {
    expect.hasAssertions();

    const bytes = await withBold(await bytesOf(BOLD));
    const found = checkFonts({ bytesOf: bytes, letters: new Set(['\u{10FFFF}']), manifest: MANIFEST });

    expect(found).toContainEqual(expectedAt(`source/foundations/typeface/${BOLD}`, 'has no drawing for'));
  });

  it('refuses a face that the manifest no longer lists, though its file stands there', async () => {
    expect.hasAssertions();

    const manifest = structuredClone(MANIFEST);
    manifest.files = manifest.files.filter(({ name }) => name !== 'Exo2-SemiBoldItalic.ttf');
    const present = ['Exo2-SemiBold.ttf', 'Exo2-SemiBoldItalic.ttf', BOLD, 'OFL.txt'];
    const bytes = await withBold(await bytesOf(BOLD));
    const found = checkFonts({ bytesOf: bytes, letters: new Set(FIXED_LINE), manifest, present });

    expect(found).toContainEqual(expectedAt('source/foundations/typeface/Exo2-SemiBoldItalic.ttf', 'does not list it'));
  });

  it('refuses two rows for the same weight and style', async () => {
    expect.hasAssertions();

    const manifest = structuredClone(MANIFEST);
    manifest.files.push({ name: 'Exo2-BoldAgain.ttf' });
    const bold = await bytesOf(BOLD);
    const withAgain = new Map<string, Readonly<Uint8Array>>([...(await withBold(bold)), ['Exo2-BoldAgain.ttf', bold]]);
    const found = checkFonts({ bytesOf: withAgain, letters: new Set(FIXED_LINE), manifest });

    expect(found).toContainEqual(expectedAt('source/foundations/typeface/Exo2-BoldAgain.ttf', 'already gives'));
  });

  it('lets the ttf form through the forms check', () => {
    expect(checkForms([`source/foundations/typeface/${BOLD}`], [])).toStrictEqual([]);
  });
});
