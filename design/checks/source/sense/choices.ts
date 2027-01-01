// Gate 4, choices: a token has one owner, each answer to a choice gives the same tokens, and the entry names only what
// Is there. Else the order of the files, or an answer that was given before, would decide in silence.
import type { Finding } from '#checks/finding.ts';
import { asRecord } from '#checks/record.ts';
import { extensionOf, refsIn } from '#checks/source/definitions.ts';
import { expectedSchema } from '#checks/source/form.ts';
import type { Definition, Definitions } from '#checks/source/definitions.ts';
import { at, refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';
import { checkFamily } from './family.ts';

/** From the general to the special: a later one has the last word, and a token stands in one of them. */
const ORDER = ['reference', 'faction', 'space', 'input', 'motion', 'player'];

const ownerOf = ({ choice }: Definition): string => choice ?? 'reference';

const sameValue = (one: Definition, other: Definition): boolean =>
  JSON.stringify([one.value, one.made]) === JSON.stringify([other.value, other.made]);

const checkOwners = (all: readonly Definition[]): readonly Finding[] => {
  const owners = new Map<string, Definition>();
  return all.flatMap((one) => {
    const { document, keys, name, type } = one;
    const first = owners.get(name) ?? one;
    owners.set(name, first);
    if (ownerOf(first) !== ownerOf(one) || (one.choice === undefined && first !== one)) {
      return [refuse({ allowed: `one owner; it stands in ${first.document.name} already`, document, keys })];
    }
    return first.type === type ? [] : [refuse({ allowed: first.type, document, keys: [...keys, '$type'] })];
  });
};

/** Within one answer a later file may change an earlier one, and then it does change it. */
const checkRepeats = (all: readonly Definition[]): readonly Finding[] => {
  const before = new Map<string, Definition>();
  return all.flatMap((one) => {
    const id = JSON.stringify([one.choice, one.answer, one.name]);
    const other = before.get(id);
    before.set(id, one);
    return other !== undefined && one.choice !== undefined && sameValue(one, other)
      ? [
          refuse({
            allowed: `another value than in ${other.document.name}, or none`,
            document: one.document,
            keys: one.keys,
          }),
        ]
      : [];
  });
};

const checkAnswers = ({ all, choices, entry }: Definitions): readonly Finding[] =>
  choices.flatMap(({ answers, id }) => {
    const own = all.filter(({ choice }) => choice === id);
    const names = new Set(own.map(({ name }) => name));
    return answers.flatMap((answer) => {
      const given = new Set(own.filter((one) => one.answer === answer).map(({ name }) => name));
      const missing = [...names].filter((name) => !given.has(name));
      const keys = ['modifiers', id, 'contexts', answer];
      return missing.map((name) =>
        refuse({ allowed: `files that give ${name}, as another answer does`, document: entry, keys }),
      );
    });
  });

/** A sentence stands once: where the token has its first value, or where a later file changes it and says why. */
const checkDescriptions = (definitions: Definitions): readonly Finding[] => {
  const first = new Map(definitions.choices.map(({ answers, id }) => [id, answers[0]]));
  const texts = new Map<string, string | undefined>();
  return definitions.all.flatMap(({ answer, choice, description, document, keys, name }) => {
    const isFirst = choice === undefined || first.get(choice) === answer;
    const isSecondTime = description !== undefined && texts.get(name) === description;
    texts.set(name, texts.get(name) ?? description);
    if (isFirst && description === undefined) {
      return [refuse({ allowed: 'a $description that says what it is for', document, keys })];
    }
    return isSecondTime && !isFirst
      ? [refuse({ allowed: 'no sentence that stands elsewhere', document, keys: [...keys, '$description'] })]
      : [];
  });
};

/** An answer is called as the last of its files is, so that a slip in one of the two is seen. */
const checkNames = ({ choices, entry }: Definitions): readonly Finding[] => {
  const modifiers = asRecord(asRecord(entry.value)['modifiers']);
  const wrong = choices.flatMap(({ answers, id }) =>
    answers.flatMap((answer) => {
      const keys = [id, 'contexts', answer];
      const last = refsIn(at(modifiers, keys)).at(-1) ?? '';
      return new RegExp(`[/-]${RegExp.escape(answer)}(?:\\.json)?$`, 'u').test(last) ? [] : [keys];
    }),
  );
  return [
    ...Object.keys(modifiers)
      .filter((id) => !ORDER.slice(1).includes(id))
      .map((id) => refuse({ allowed: ORDER.slice(1).join(', '), document: entry, keys: ['modifiers', id] })),
    ...wrong.map((keys) =>
      refuse({ allowed: 'the name of its last file', document: entry, keys: ['modifiers', ...keys] }),
    ),
  ];
};

const checkEntry = ({ choices, entry }: Definitions): readonly Finding[] => {
  const known = new Map(choices.map(({ answers, id }) => [id, answers]));
  const { modifiers, resolutionOrder } = asRecord(entry.value);
  const order = ORDER.map((id) => ({ $ref: id === 'reference' ? '#/sets/reference' : `#/modifiers/${id}` }));
  const defaults = Object.entries(asRecord(modifiers)).filter(
    ([, modifier]) => !(String(asRecord(modifier)['default']) in asRecord(asRecord(modifier)['contexts'])),
  );
  const conditions = choices.flatMap(({ answers, id, takenWhen }) =>
    Object.keys(takenWhen)
      .filter((answer) => !answers.slice(1).includes(answer))
      .map((answer) => ['modifiers', id, '$extensions', 'io.github.draiget.scfa-re', 'taken-when', answer]),
  );
  const previews = Object.entries(asRecord(extensionOf(entry.value)['previews'])).flatMap(([device, chosen]) =>
    Object.entries(asRecord(chosen))
      .filter(([id, answer]) => known.get(id)?.includes(String(answer)) !== true)
      .map(([id]) => ['$extensions', 'io.github.draiget.scfa-re', 'previews', device, id]),
  );
  const isOrdered = JSON.stringify(order) === JSON.stringify(resolutionOrder);
  return [
    ...(isOrdered ? [] : [refuse({ allowed: ORDER.join(', '), document: entry, keys: ['resolutionOrder'] })]),
    ...defaults.map(([id]) =>
      refuse({ allowed: 'an answer of this choice', document: entry, keys: ['modifiers', id, 'default'] }),
    ),
    ...conditions.map((keys) =>
      refuse({ allowed: 'an answer of this choice that is not the first', document: entry, keys }),
    ),
    ...previews.map((keys) => refuse({ allowed: 'a choice and one of its answers', document: entry, keys })),
  ];
};

/** A file that the entry does not name is read by nobody; a name without a file gives nothing. */
const refsOfEntry = (entry: Document): readonly string[] => [
  ...refsIn(at(entry.value, ['sets', 'reference', 'sources'])),
  ...Object.values(asRecord(at(entry.value, ['modifiers']))).flatMap((modifier) =>
    Object.values(asRecord(asRecord(modifier)['contexts'])).flatMap((sources) => refsIn(sources)),
  ),
];

/** A tokens file: what the form gate classes as tokens, and the token folders of the foundations. */
const isTokens = (name: string): boolean =>
  expectedSchema(name)?.endsWith('tokens.schema.json') === true ||
  /^foundations\/(?:tokens|themes|typeface)\//u.test(name);

const checkFiles = (entry: Document, documents: ReadonlyMap<string, Document>): readonly Finding[] => {
  const named = new Set(refsOfEntry(entry).map((ref) => ref.replace(/#.*$/u, '')));
  // The manifest of the typeface files holds no tokens; the font check and the sheet generator read it.
  // Every file the form gate classifies as tokens counts, beside a part as much as in the foundations.
  const forgotten = [...documents.values()].filter(
    ({ name }) => isTokens(name) && name !== 'foundations/typeface/files.json' && !named.has(name),
  );
  const missing = [...named].filter((name) => !documents.has(name));
  return [
    ...checkFamily(documents),
    ...forgotten.map((document) => refuse({ allowed: 'a file that source.json names', document, keys: [] })),
    ...missing.map((name) => ({ place: entry.name, says: `${name}: is no file; allowed: files that are there` })),
  ];
};

const checkChoices = (definitions: Definitions): readonly Finding[] => [
  ...checkEntry(definitions),
  ...checkNames(definitions),
  ...checkOwners(definitions.all),
  ...checkRepeats(definitions.all),
  ...checkAnswers(definitions),
  ...checkDescriptions(definitions),
];

export { checkChoices, checkFiles };
