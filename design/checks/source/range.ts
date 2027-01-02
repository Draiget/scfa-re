// Gate 3, the range: each number of a token against foundations/limits/numbers.json. A number without a limit is refused too, and so
// Is a limit that no token has.
import type { Finding } from '#checks/finding.ts';
import { asList, asRecord, asText } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';
import { isReference, matches } from './definitions.ts';
import type { Definition } from './definitions.ts';
import { at, refuse } from './refusal.ts';
import type { Document } from './text.ts';

const LIMITS = 'foundations/limits/numbers.json';
/** One file for each topic; together they are the limits of every number. */
const NUMBER_FILES: readonly string[] = [
  LIMITS,
  'foundations/limits/menu-numbers.json',
  'foundations/limits/room-numbers.json',
];

/** Binary fractions miss a step by less than this, and no step is as small. */
const LEFT_OVER = 1e-9;

const NUMBERS = new Set(['dimension', 'duration', 'fontWeight', 'number']);

interface Place {
  readonly keys: readonly string[];
  readonly limit: UnknownRecord;
  /** A higher least that holds for the answer to which the token belongs. */
  readonly least?: number;
}

const checkNumber = (document: Document, { keys, least: higher, limit }: Place): readonly Finding[] => {
  const number = Number(at(document.value, keys));
  const least = higher ?? Number(limit['least']);
  const most = Number(limit['most']);
  const step = Number(limit['step']);
  const start = Number(limit['least']);
  const nearest = start + Math.round((number - start) / step) * step;
  if (number >= least && number <= most && Math.abs(number - nearest) < LEFT_OVER) {
    return [];
  }
  const unit = typeof limit['unit'] === 'string' ? ` ${limit['unit']}` : '';
  const allowed = `${String(least)} to ${String(most)}${unit} in steps of ${String(step)} (${LIMITS})`;
  return [refuse({ allowed, document, keys })];
};

/** The narrowest pattern wins, so that one name can have a limit of its own beside its family. */
const kindOf = (kinds: UnknownRecord, name: string): UnknownRecord | undefined => {
  const fitting = Object.values(kinds).flatMap((kind) =>
    asList(asRecord(kind)['for'])
      .map(String)
      .filter((pattern) => matches(pattern, name))
      .map((pattern) => ({ kind: asRecord(kind), narrow: pattern.endsWith('*') ? pattern.length : Infinity })),
  );
  return fitting.toSorted((one, other) => other.narrow - one.narrow)[0]?.kind;
};

const leastFor = (kind: UnknownRecord, { answer = '', choice = '' }: Definition): number | undefined => {
  const least = at(kind, ['least-in', choice, answer]);
  return typeof least === 'number' ? least : undefined;
};

const placesInside = ({ keys, made, type, value }: Definition, inside: UnknownRecord): readonly Place[] => {
  const place = (limit: string, ...below: readonly string[]): Place => ({
    keys: [...keys, ...below],
    limit: asRecord(inside[limit]),
  });
  const extension = [...keys, '$extensions', 'io.github.draiget.scfa-re'];
  const share = { limit: asRecord(inside['share']) };
  const parts: Place[] = [];
  if ('opacity' in made) {
    parts.push({ ...share, keys: [...extension, 'opacity'] });
  }
  if ('mix' in made) {
    parts.push({ ...share, keys: [...extension, 'mix', 'share'] });
  }
  if (type === 'color' && !isReference(value)) {
    parts.push(
      ...['0', '1', '2'].map((index) => place('colour', '$value', 'components', index)),
      ...('alpha' in asRecord(value) ? [place('colour', '$value', 'alpha')] : []),
    );
  }
  if (type === 'cubicBezier') {
    parts.push(...asList(value).map((_, index) => place('curve', '$value', String(index))));
  }
  if (type === 'shadow') {
    const lengths = ['offsetX', 'offsetY', 'spread'];
    const inLayer = (index: number): readonly Place[] => [
      ...lengths.map((length) => place('shadow', '$value', String(index), length, 'value')),
      place('blur', '$value', String(index), 'blur', 'value'),
    ];
    parts.push(...asList(value).flatMap((_, index) => inLayer(index)));
  }
  return parts;
};

const checkKind = (one: Definition, kinds: UnknownRecord): readonly Finding[] => {
  const { document, keys, made, type, value } = one;
  if (!NUMBERS.has(type) || isReference(value)) {
    return [];
  }
  const kind = kindOf(kinds, one.name);
  if (kind === undefined) {
    return [refuse({ allowed: `a name that has a limit in ${LIMITS}`, document, keys })];
  }
  if (type !== kind['type']) {
    return [refuse({ allowed: String(kind['type']), document, keys: [...keys, '$type'] })];
  }
  if (type === 'number' && made['unit'] !== kind['unit']) {
    return [refuse({ allowed: `the unit ${asText(kind['unit']) || 'none'}`, document, keys })];
  }
  const least = leastFor(kind, one);
  const place = { keys: [...keys, '$value', ...(typeof value === 'number' ? [] : ['value'])], limit: kind };
  return checkNumber(document, least === undefined ? place : { ...place, least });
};

/** A pattern stands once, and at least one token has it. */
const checkPatterns = (documents: readonly Document[], all: readonly Definition[]): readonly Finding[] => {
  const seen = new Set<string>();
  return documents.flatMap((limits) =>
    Object.entries(asRecord(at(limits.value, ['kinds']))).flatMap(([id, kind]) =>
      asList(asRecord(kind)['for']).flatMap((given, index) => {
        const pattern = String(given);
        const keys = ['kinds', id, 'for', String(index)];
        const isUsed = all.some(({ name, type }) => NUMBERS.has(type) && matches(pattern, name));
        const isSecond = seen.has(pattern);
        seen.add(pattern);
        return isUsed && !isSecond
          ? []
          : [refuse({ allowed: 'a name that a token has, once', document: limits, keys })];
      }),
    ),
  );
};

/** The kinds and the inside limits of every limit file, one kind and one inside limit once over all of them. */
const mergedOf = (
  documents: readonly Document[],
  place: string,
): { readonly found: readonly Finding[]; readonly merged: UnknownRecord } => {
  const merged: Record<string, unknown> = {};
  const found = documents.flatMap((document) =>
    Object.entries(asRecord(at(document.value, [place]))).flatMap(([id, given]) => {
      const second = id in merged && JSON.stringify(merged[id]) !== JSON.stringify(given);
      if (!(id in merged)) {
        merged[id] = given;
      }
      return second ? [refuse({ allowed: 'one limit, the same in every file', document, keys: [place, id] })] : [];
    }),
  );
  return { found, merged };
};

const checkRange = (all: readonly Definition[], documents: readonly Document[]): readonly Finding[] => {
  const kinds = mergedOf(documents, 'kinds');
  const inside = mergedOf(documents, 'inside');
  return [
    ...kinds.found,
    ...inside.found,
    ...checkPatterns(documents, all),
    ...all.flatMap((one) => [
      ...checkKind(one, kinds.merged),
      ...placesInside(one, inside.merged).flatMap((place) => checkNumber(one.document, place)),
    ]),
  ];
};

export { NUMBER_FILES, checkRange };
