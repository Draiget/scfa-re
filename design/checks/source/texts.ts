// The words of the source, as the gates and both generators read them.
import { charactersIn } from '#checks/files/file-size.ts';
import type { Finding } from '#checks/finding.ts';
import { asRecord, asText } from '#checks/record.ts';
import { refuse } from './refusal.ts';
import type { Document } from './text.ts';

interface Text {
  /** `actions/launch`, the file and the key. */
  readonly name: string;
  readonly english: string;
  readonly mostLetters: number;
  readonly document: Document;
  readonly keys: readonly string[];
}

const TEXTS = 'foundations/words/';

const textsIn = (documents: ReadonlyMap<string, Document>): readonly Text[] =>
  [...documents.values()]
    .filter(({ name }) => name.startsWith(TEXTS))
    .flatMap((document) =>
      Object.entries(asRecord(document.value))
        .filter(([key]) => !key.startsWith('$'))
        .map(([key, given]) => ({
          document,
          english: asText(asRecord(given)['english']),
          keys: [key],
          mostLetters: Number(asRecord(given)['most-letters']),
          name: `${document.name.slice(TEXTS.length, -'.json'.length)}/${key}`,
        })),
    );

/** The words fit their place in English. */
const checkTexts = (texts: readonly Text[]): readonly Finding[] =>
  texts
    .filter(({ english, mostLetters }) => charactersIn(english) > mostLetters)
    .map(({ document, keys, mostLetters }) =>
      refuse({ allowed: `${String(mostLetters)} letters at most`, document, keys: [...keys, 'english'] }),
    );

export { checkTexts, textsIn };
export type { Text };
