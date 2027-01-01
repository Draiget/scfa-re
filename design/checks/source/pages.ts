// The pages of the interface as the gates and the generators read them: one file each below screens/.
import { asList, asRecord, asText } from '#checks/record.ts';
import type { Document } from './text.ts';

interface Mode {
  readonly id: string;
  readonly says: string;
  /** What can be chosen, each with its sentence; the first one stands when nobody chose. */
  readonly answers: readonly { readonly id: string; readonly says: string }[];
}

interface Page {
  /** The name of its file, by which other pages and the address of the preview call it. */
  readonly id: string;
  readonly document: Document;
  readonly name: string;
  readonly says: string;
  readonly kind: string;
  /** Whether its look is decided; nothing when its file does not say it. */
  readonly designed: boolean | undefined;
  /** The page from which it is reached; only the first page has none. */
  readonly from: string | undefined;
  readonly openedBy: string;
  readonly modes: readonly Mode[];
  readonly parts: readonly string[];
  readonly words: readonly string[];
  readonly leadsTo: readonly { readonly says: string; readonly to: string }[];
  /** What is not there yet and no other file shows, in plain words; empty when nothing is missing. */
  readonly missing: readonly string[];
}

const FOLDER = 'screens/';

const modesIn = (given: unknown): readonly Mode[] =>
  Object.entries(asRecord(given)).map(([id, mode]) => {
    const { 'one-of': answers, says } = asRecord(mode);
    return {
      answers: Object.entries(asRecord(answers)).map(([answer, sentence]) => ({ id: answer, says: asText(sentence) })),
      id,
      says: asText(says),
    };
  });

const pageIn = (document: Document): Page => {
  const { $description: says, designed, from, kind, modes, name, parts, words, ...others } = asRecord(document.value);
  return {
    designed: typeof designed === 'boolean' ? designed : undefined,
    document,
    from: typeof from === 'string' ? from : undefined,
    id: (document.name.split('/').at(-1) ?? '').slice(0, -'.json'.length),
    kind: asText(kind),
    leadsTo: Object.entries(asRecord(others['leads-to'])).map(([to, how]) => ({ says: asText(how), to })),
    missing: asList(others['missing']).map(String),
    modes: modesIn(modes),
    name: asText(name),
    openedBy: asText(others['opened-by']),
    parts: asList(parts).map(String),
    says: asText(says),
    words: asList(words).map(String),
  };
};

/** A page file stands three segments deep: screens/, its section, its name. */
const PAGE_DEPTH = 3;

/** A page file stands in its section folder below screens/; the screens of the scenes group are elements. */
const isPage = ({ name }: Document): boolean =>
  name.startsWith(FOLDER) && !name.startsWith(`${FOLDER}scenes/`) && name.split('/').length === PAGE_DEPTH;

const pagesIn = (documents: ReadonlyMap<string, Document>): readonly Page[] =>
  [...documents.values()].filter((document) => isPage(document)).map((document) => pageIn(document));

export { pagesIn };
export type { Page };
