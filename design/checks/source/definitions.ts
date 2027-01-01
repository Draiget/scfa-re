// Every token of the source in one list, with the place where it stands and the choice that gives it. The entry file
// Decides the order; the gates after the form and both generators go through this list and read no file again.
import { asList, asRecord, asText } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';
import { at } from './refusal.ts';
import type { Document } from './text.ts';

const EXTENSION = 'io.github.draiget.scfa-re';

const ENTRY = 'source.json';

const LEVELS = new Set(['primitives', 'components', 'widgets', 'layouts', 'screens']);

/** A file beside its member stands four segments deep: level, group, member, file. */
const BESIDE_DEPTH = 4;

/** The member whose tokens a file beside it holds (any file there but its own); the folder is the one place that says it. */
const ownerOf = (file: string): string | undefined => {
  const parts = file.split('/');
  const [level = '', , own = '', base = ''] = parts;
  return parts.length === BESIDE_DEPTH && LEVELS.has(level) && base !== `${own}.json` ? own : undefined;
};

/** A question of which the player or the device decides the answer. The first answer is taken when nobody chose. */
interface Choice {
  readonly id: string;
  readonly answers: readonly string[];
  /** What a device has to be, so that an answer is taken by itself. */
  readonly takenWhen: UnknownRecord;
}

interface Definition {
  readonly name: string;
  readonly type: string;
  readonly value: unknown;
  /** What the standard has no word for: mix, opacity or unit. */
  readonly made: UnknownRecord;
  readonly description: string | undefined;
  readonly document: Document;
  readonly keys: readonly string[];
  /** The choice and its answer; none for what stands always. */
  readonly choice?: string;
  readonly answer?: string;
  /** The member whose tokens these are; undefined for what stands for all. */
  readonly ofPart: string | undefined;
}

interface Definitions {
  readonly entry: Document;
  readonly choices: readonly Choice[];
  readonly all: readonly Definition[];
  /** Names, or beginnings of names with -* at the end, of the tokens from which the others are made. */
  readonly raw: readonly string[];
}

type Owner = Pick<Definition, 'answer' | 'choice'>;

const nameIn = (reference: string): string => reference.slice(1, -1);

const isReference = (value: unknown): value is string => typeof value === 'string' && value.startsWith('{');

const matches = (pattern: string, name: string): boolean =>
  pattern.endsWith('-*') ? name.startsWith(pattern.slice(0, -1)) : name === pattern;

const refsIn = (sources: unknown): readonly string[] => asList(sources).map((one) => String(asRecord(one)['$ref']));

const extensionOf = (value: unknown): UnknownRecord => asRecord(at(value, ['$extensions', EXTENSION]));

const tokensIn = (documents: ReadonlyMap<string, Document>, ref: string, owner: Owner): readonly Definition[] => {
  const [file = '', pointer = ''] = ref.split('#/');
  const document = documents.get(file);
  const ofPart = ownerOf(file);
  if (document === undefined) {
    return [];
  }
  const above = pointer === '' ? [] : [pointer];
  return Object.entries(asRecord(at(document.value, above)))
    .filter(([name]) => !name.startsWith('$'))
    .map(([name, given]) => {
      const token = asRecord(given);
      const description = token['$description'];
      return {
        ...owner,
        description: typeof description === 'string' ? description : undefined,
        document,
        keys: [...above, name],
        made: extensionOf(token),
        name,
        ofPart,
        type: asText(token['$type']),
        value: token['$value'],
      };
    });
};

const definitionsOf = (documents: ReadonlyMap<string, Document>, entry: Document): Definitions => {
  const modifiers = Object.entries(asRecord(at(entry.value, ['modifiers'])));
  const always = refsIn(at(entry.value, ['sets', 'reference', 'sources']));
  const chosen = modifiers.flatMap(([choice, modifier]) =>
    Object.entries(asRecord(asRecord(modifier)['contexts'])).flatMap(([answer, sources]) =>
      refsIn(sources).flatMap((ref) => tokensIn(documents, ref, { answer, choice })),
    ),
  );
  return {
    all: [...always.flatMap((ref) => tokensIn(documents, ref, {})), ...chosen],
    choices: modifiers.map(([id, modifier]) => {
      const first = asText(asRecord(modifier)['default']);
      const answers = Object.keys(asRecord(asRecord(modifier)['contexts']));
      return {
        answers: [first, ...answers.filter((answer) => answer !== first)],
        id,
        takenWhen: asRecord(extensionOf(modifier)['taken-when']),
      };
    }),
    entry,
    raw: asList(extensionOf(entry.value)['raw']).map(String),
  };
};

const isRaw = ({ raw }: Definitions, name: string): boolean => raw.some((pattern) => matches(pattern, name));

/** A token of one part, such as `button-text`. Its file bears the name of the part. */
const isOfPart = ({ ofPart }: Definition): boolean => ofPart !== undefined;

export { ENTRY, EXTENSION, definitionsOf, extensionOf, isOfPart, isRaw, isReference, matches, nameIn, refsIn };
export type { Choice, Definition, Definitions };
