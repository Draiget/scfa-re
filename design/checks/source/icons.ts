// The signs of the source. A file that has the name of a choice has a sign for each of its answers, and no other.
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord } from '#checks/record.ts';
import type { Choice } from './definitions.ts';
import { refuse } from './refusal.ts';
import type { Document } from './text.ts';

interface Icon {
  /** The name of its file. */
  readonly set: string;
  readonly id: string;
  /** The side of the square in which it is drawn. */
  readonly box: number;
  /** Paths whose inside is filled. */
  readonly areas: readonly string[];
  /** Paths that are drawn as a line. */
  readonly lines: readonly string[];
  readonly document: Document;
}

const ICONS = 'foundations/icons/';

const iconsIn = (documents: ReadonlyMap<string, Document>): readonly Icon[] =>
  [...documents.values()]
    .filter(({ name }) => name.startsWith(ICONS))
    .flatMap((document) =>
      Object.entries(asRecord(document.value))
        .filter(([key]) => !key.startsWith('$'))
        .map(([id, given]) => {
          const { areas, box, lines } = asRecord(given);
          return {
            areas: asList(areas).map(String),
            box: Number(box),
            document,
            id,
            lines: asList(lines).map(String),
            set: document.name.slice(ICONS.length, -'.json'.length),
          };
        }),
    );

/** A sign that is missing would be an empty button, and one too many a sign that nobody sees. */
const checkIcons = (icons: readonly Icon[], choices: readonly Choice[]): readonly Finding[] =>
  choices.flatMap(({ answers, id: choice }) => {
    const own = icons.filter(({ set }) => set === choice);
    const [first] = own;
    if (first === undefined) {
      return [];
    }
    const { document } = first;
    const allowed = `one sign for each of ${answers.join(', ')}`;
    const drawn = new Set(own.map(({ id }) => id));
    return [
      ...answers.filter((answer) => !drawn.has(answer)).map(() => refuse({ allowed, document, keys: [first.id] })),
      ...own.filter(({ id }) => !answers.includes(id)).map(({ id }) => refuse({ allowed, document, keys: [id] })),
    ];
  });

export { checkIcons, iconsIn };
export type { Icon };
