// The source after its four gates: text, form, range, sense. A generator takes a CheckedSource and nothing else, and
// This file alone makes one. The first gate that refuses a file ends the check, as the next one builds on it.
import type { SourceFile } from '#checks/files/files.ts';
import type { Finding } from '#checks/finding.ts';
import type { CheckedSource } from './checked-source.ts';
import { ENTRY, definitionsOf } from './definitions.ts';
import { checkForm } from './form.ts';
import type { Validators } from './form.ts';
import { contentsOf } from './contents.ts';
import { FILE as GROUPS } from './groups.ts';
import { NUMBER_FILES, checkRange } from './range.ts';
import { checkFiles } from './sense/choices.ts';
import { COLOURS, SCALES, checkSense } from './sense/sense.ts';
import { digestOf, isSchema } from './source-files.ts';
import { readDocument } from './text.ts';
import type { Document } from './text.ts';
import { valuesOf } from './values.ts';

/** Every way of the generators and gates to these files goes by their name. */
const NEEDED = [ENTRY, ...NUMBER_FILES, COLOURS, SCALES, 'planned.json', GROUPS];

/** The gates in their order. */
type Gate = 'text' | 'form' | 'range' | 'sense';

interface SourceResult {
  /** The one that has refused something. */
  readonly gate?: Gate;
  readonly found: readonly Finding[];
  /** Missing when a gate has refused something. */
  readonly source?: CheckedSource;
}

/**
 * What may stand below the source without being a JSON document: a map in Markdown, and the typeface files,
 * which the typeface check reads as bytes. Anything else would pass every gate unread.
 */
const isBeside = ({ name }: SourceFile): boolean =>
  name.endsWith('.md') ||
  name === 'foundations/typeface/OFL.txt' ||
  (name.startsWith('foundations/typeface/') && name.endsWith('.ttf'));

/** The files below the source that no gate has a place for, each named. */
const besideFindings = (all: readonly SourceFile[]): readonly Finding[] =>
  all
    .filter((file) => !file.name.endsWith('.json') && !isBeside(file))
    .map((file) => ({
      place: file.name,
      says: 'no kind of file has this place; allowed: a JSON document, a map in Markdown, the files of the typeface',
    }));

interface ReadDocuments {
  readonly documents: ReadonlyMap<string, Document>;
  /** What the text gate refused; the documents stand when this is empty. */
  readonly refused: readonly Finding[];
}

/** The JSON files read as documents, and what the text gate refused while reading them. */
const documentsOf = (files: readonly SourceFile[]): ReadDocuments => {
  const read = files.map((file) => readDocument(file));
  return {
    documents: new Map(read.flatMap(({ document }) => (document === undefined ? [] : [[document.name, document]]))),
    refused: read.flatMap(({ found }) => found),
  };
};

/** What the form gate found: a needed file missing, and each document against its form. */
const formFindings = (documents: ReadonlyMap<string, Document>, validators: Validators): readonly Finding[] => [
  ...NEEDED.filter((name) => !documents.has(name)).map((name) => ({
    place: name,
    says: 'is missing; the source needs it',
  })),
  ...[...documents.values()].flatMap((document) => checkForm(document, validators)),
];

const checkSource = (all: readonly SourceFile[], validators: Validators): SourceResult => {
  const beside = besideFindings(all);
  if (beside.length > 0) {
    return { found: beside, gate: 'form' };
  }
  const files = all.filter((file) => !isSchema(file) && file.name.endsWith('.json'));
  const { documents, refused } = documentsOf(files);
  if (refused.length > 0) {
    return { found: refused, gate: 'text' };
  }
  const form = formFindings(documents, validators);
  const entry = documents.get(ENTRY);
  const limits = NUMBER_FILES.flatMap((name) => documents.get(name) ?? []);
  if (form.length > 0 || entry === undefined || limits.length < 2) {
    return { found: form, gate: 'form' };
  }
  const lists = checkFiles(entry, documents);
  const definitions = definitionsOf(documents, entry);
  const range = lists.length > 0 ? lists : checkRange(definitions.all, limits);
  if (range.length > 0) {
    return { found: range, gate: 'range' };
  }
  const source: CheckedSource = {
    ...contentsOf(documents, definitions),
    definitions,
    digest: digestOf(files),
    documents,
    values: valuesOf(definitions),
  };
  const found = checkSense(source);
  return found.length > 0 ? { found, gate: 'sense' } : { found, source };
};

export { checkSource };
export type { Gate, SourceResult };
