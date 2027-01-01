// Gate 2, the form: each file of the source against its JSON Schema. Ajv judges; this file says which schema a file has
// And turns what Ajv found into the words of a refusal.
import { Ajv2020 } from 'ajv/dist/2020.js';
import type { ErrorObject } from 'ajv';
import path from 'node:path';
import type { Finding } from '#checks/finding.ts';
import { asRecord, isRecord } from '#checks/record.ts';
import { refuse } from './refusal.ts';
import type { Document } from './text.ts';

const SCHEMAS = 'schema/';

/** Ajv reports them beside the error that they lead to. */
const LEADS_ELSEWHERE = new Set(['if', 'anyOf', 'oneOf', 'allOf', 'propertyNames']);

type Validators = ReadonlyMap<string, (document: Document) => readonly Finding[]>;

const keysOf = (pointer: string): readonly string[] =>
  pointer
    .split('/')
    .slice(1)
    .map((key) => key.replaceAll('~1', '/').replaceAll('~0', '~'));

const textOf = (value: unknown): string => (typeof value === 'string' ? value : JSON.stringify(value));

/** What the schema says about the place in its own words; else what Ajv says. */
const allowedBy = ({ keyword, message, params, parentSchema }: ErrorObject): string => {
  const { description: inWords } = asRecord(parentSchema);
  if (keyword === 'enum' && Array.isArray(params['allowedValues'])) {
    return params['allowedValues'].map((value: unknown) => textOf(value)).join(', ');
  }
  return typeof inWords === 'string' ? inWords : (message ?? keyword);
};

const findingOf = (document: Document, error: ErrorObject): Finding => {
  const { instancePath, keyword, params, propertyName } = error;
  const keys = keysOf(instancePath);
  const unknown: unknown = params['additionalProperty'];
  if (typeof unknown === 'string') {
    return refuse({ allowed: `no field of this name; ${allowedBy(error)}`, document, keys: [...keys, unknown] });
  }
  const missing: unknown = params['missingProperty'];
  if (typeof missing === 'string') {
    return refuse({ allowed: `"${missing}" has to stand here too`, document, keys });
  }
  if (propertyName !== undefined) {
    return refuse({ allowed: `as a key, ${allowedBy(error)}`, document, keys: [...keys, propertyName] });
  }
  return refuse({ allowed: keyword === 'uniqueItems' ? 'nothing twice' : allowedBy(error), document, keys });
};

/** The path of the schema below the source, for a file below the source. Every file names its own one. */
const schemaOf = (document: Document): string => {
  const named = isRecord(document.value) ? document.value['$schema'] : undefined;
  return typeof named === 'string' ? path.posix.join(path.posix.dirname(document.name), named) : '';
};

/** What a folder of the source holds. A file in another place is refused, so that none is forgotten. */
const HOMES: readonly (readonly [folder: RegExp, schema: string])[] = [
  [/^source\.json$/u, 'source'],
  [/^previews\.json$/u, 'previews'],
  [/^planned\.json$/u, 'planned'],
  [/^groups\.json$/u, 'groups'],
  [/^foundations\/themes\/player\/[a-z-]+\.json$/u, 'players'],
  [/^foundations\/typeface\/files\.json$/u, 'fonts'],
  [
    /^foundations\/(?:tokens\/(?:palette|purpose)|themes\/(?:faction|space|input|motion)|typeface)\/[a-z-]+\.json$/u,
    'tokens',
  ],
  [/^foundations\/limits\/(?<own>numbers|menu-numbers|scales|colours)\.json$/u, '$<own>'],
  [/^foundations\/limits\/room-numbers\.json$/u, 'numbers'],
  [/^devices\/[a-z0-9-]+\.json$/u, 'device'],
  [/^foundations\/icons\/[a-z-]+\.json$/u, 'icons'],
  [/^screens\/(?!scenes\/)[a-z-]+\/[a-z][a-z0-9-]*\.json$/u, 'page'],
  [/^foundations\/words\/[a-z-]+\.json$/u, 'texts'],
  [
    /^(?:primitives|components|widgets|layouts|screens)\/[a-z-]+\/(?<own>[a-z][a-z0-9-]*)\/\k<own>\.json$/u,
    'part/part',
  ],
  [/^(?:primitives|components|widgets|layouts|screens)\/[a-z-]+\/[a-z][a-z0-9-]*\/[a-z][a-z0-9-]*\.json$/u, 'tokens'],
];

const expectedSchema = (name: string): string | undefined => {
  const home = HOMES.find(([folder]) => folder.test(name));
  return home === undefined ? undefined : `${SCHEMAS}${name.replace(home[0], home[1])}.schema.json`;
};

const validatorsOf = (schemas: readonly Document[]): Validators => {
  const ajv = new Ajv2020({ allErrors: true, discriminator: true, strict: true, strictRequired: false, verbose: true });
  ajv.addVocabulary(['$description']);
  for (const { name, value } of schemas) {
    if (!isRecord(value)) {
      throw new TypeError(`${name}: is no schema`);
    }
    ajv.addSchema(value, name);
  }
  return new Map(
    schemas.map(({ name }) => [
      name,
      (document: Document): readonly Finding[] => {
        const validate = ajv.getSchema(name);
        if (validate === undefined || validate(document.value) === true) {
          return [];
        }
        const errors = validate.errors ?? [];
        const told = errors.filter(({ keyword }) => !LEADS_ELSEWHERE.has(keyword));
        return (told.length > 0 ? told : errors).map((error) => findingOf(document, error));
      },
    ]),
  );
};

const checkForm = (document: Document, validators: Validators): readonly Finding[] => {
  const expected = expectedSchema(document.name);
  const validate = expected === undefined ? undefined : validators.get(expected);
  if (validate === undefined) {
    return [{ place: document.name, says: 'no kind of file has this place; allowed: the folders of README.md' }];
  }
  return schemaOf(document) === expected
    ? validate(document)
    : [refuse({ allowed: `the path to ${String(expected)}`, document, keys: ['$schema'] })];
};

export { SCHEMAS, checkForm, expectedSchema, validatorsOf };
export type { Validators };
