// Reading a font file whole: whether it is TrueType, and the cmap table that says which letters it draws.
// The layout of the table stands here in named bytes: a directory of tables after a twelve-byte header,
// The cmap header and its encoding records, and the two subtable forms read here, format 4 and format 12.

const TABLE_COUNT_AT = 4;
const TABLE_RECORDS_AT = 12;
const TABLE_RECORD_SIZE = 16;
const TAG_LENGTH = 4;
const TABLE_OFFSET_AT = 8;
const RECORDS_AT = 4;
const ENCODING_RECORD_SIZE = 8;
const SUBTABLE_AT = 4;
const SEGCOUNT_AT = 6;
const ENDCODE_AT = 14;
const NGROUPS_AT = 12;
const GROUPS_AT = 16;
const GROUP_SIZE = 12;
const GROUP_END_AT = 4;
const GROUP_GLYPH_AT = 8;
/** Cmap format 4: the code points stand in segments, each with its start, its end and its delta. */
const FORMAT_SEGMENTS = 4;
/** Cmap format 12: the code points stand in groups, each with its first, its last and its first glyph. */
const FORMAT_GROUPS = 12;
/** The platform of Windows, whose full repertoire encoding is the subtable to take first. */
const PLATFORM_WINDOWS = 3;
/** The full repertoire encoding of a platform. */
const ENCODING_FULL = 10;
/** The score of a subtable that no preference names. */
const LAST_RESORT = 9;
/** How many values a word of two bytes holds; a glyph worked out wraps at this. */
const WORD_SPACE = 65_536;

type Cmap = (codePoint: number) => boolean;

const viewOf = (bytes: Readonly<Uint8Array>): DataView =>
  new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);

const u16 = (bytes: Readonly<Uint8Array>, at: number): number => viewOf(bytes).getUint16(at);
const u32 = (bytes: Readonly<Uint8Array>, at: number): number => viewOf(bytes).getUint32(at);
const i16 = (bytes: Readonly<Uint8Array>, at: number): number => viewOf(bytes).getInt16(at);

/** The tag of four bytes at a place, as the letters it stands for. */
const tagOf = (bytes: Readonly<Uint8Array>, at: number): string =>
  Array.from(bytes.slice(at, at + TAG_LENGTH), (byte) => String.fromCodePoint(byte)).join('');

const format4 = (bytes: Readonly<Uint8Array>, at: number): Cmap => {
  const segments = u16(bytes, at + SEGCOUNT_AT) / 2;
  const endAt = at + ENDCODE_AT;
  const startAt = endAt + segments * 2 + 2;
  const deltaAt = startAt + segments * 2;
  const rangeAt = deltaAt + segments * 2;
  return (codePoint) => {
    for (let segment = 0; segment < segments; segment += 1) {
      const start = u16(bytes, startAt + segment * 2);
      if (codePoint >= start && codePoint <= u16(bytes, endAt + segment * 2)) {
        const delta = i16(bytes, deltaAt + segment * 2);
        const range = u16(bytes, rangeAt + segment * 2);
        if (range === 0) {
          return (codePoint + delta) % WORD_SPACE !== 0;
        }
        const glyph = u16(bytes, rangeAt + segment * 2 + range + (codePoint - start) * 2);
        return glyph !== 0 && (glyph + delta) % WORD_SPACE !== 0;
      }
    }
    return false;
  };
};

const format12 = (bytes: Readonly<Uint8Array>, at: number): Cmap => {
  const groups = u32(bytes, at + NGROUPS_AT);
  return (codePoint) => {
    for (let group = 0; group < groups; group += 1) {
      const atGroup = at + GROUPS_AT + group * GROUP_SIZE;
      if (codePoint >= u32(bytes, atGroup) && codePoint <= u32(bytes, atGroup + GROUP_END_AT)) {
        return u32(bytes, atGroup + GROUP_GLYPH_AT) + (codePoint - u32(bytes, atGroup)) !== 0;
      }
    }
    return false;
  };
};

interface Subtable {
  readonly at: number;
  readonly format: number;
  readonly score: number;
}

/** How much a subtable is preferred: the grouped full repertoire on Windows first, then any grouped one. */
const scoreOf = (format: number, platform: number, encoding: number): number => {
  if (format === FORMAT_GROUPS && platform === PLATFORM_WINDOWS && encoding === ENCODING_FULL) {
    return 0;
  }
  if (format === FORMAT_GROUPS && platform === 0) {
    return 1;
  }
  return format === FORMAT_SEGMENTS ? 2 : LAST_RESORT;
};

/** The subtables of the cmap at a place, best first. */
const subtablesOf = (bytes: Readonly<Uint8Array>, cmapAt: number): readonly Subtable[] => {
  const records = u16(bytes, cmapAt + 2);
  const subtables: Subtable[] = [];
  for (let record = 0; record < records; record += 1) {
    const at = cmapAt + RECORDS_AT + record * ENCODING_RECORD_SIZE;
    const platform = u16(bytes, at);
    const encoding = u16(bytes, at + 2);
    const sub = cmapAt + u32(bytes, at + SUBTABLE_AT);
    const format = u16(bytes, sub);
    subtables.push({ at: sub, format, score: scoreOf(format, platform, encoding) });
  }
  return subtables.toSorted((one, other) => one.score - other.score);
};

/** Whether the file draws a letter: its cmap table, taken whole from the file. */
const cmapOf = (bytes: Readonly<Uint8Array>): Cmap => {
  const count = u16(bytes, TABLE_COUNT_AT);
  let cmapAt = -1;
  for (let table = 0; table < count; table += 1) {
    const at = TABLE_RECORDS_AT + table * TABLE_RECORD_SIZE;
    if (tagOf(bytes, at) === 'cmap') {
      cmapAt = u32(bytes, at + TABLE_OFFSET_AT);
    }
  }
  if (cmapAt < 0) {
    throw new Error('no cmap table');
  }
  const [best] = subtablesOf(bytes, cmapAt);
  if (best === undefined) {
    throw new Error('no cmap subtable');
  }
  return best.format === FORMAT_GROUPS ? format12(bytes, best.at) : format4(bytes, best.at);
};

const isTrueType = (bytes: Readonly<Uint8Array>): boolean =>
  bytes.length > TABLE_RECORDS_AT &&
  ((bytes[0] === 0 && bytes[1] === 1 && bytes[2] === 0 && bytes[3] === 0) || tagOf(bytes, 0) === 'true');

export { cmapOf, isTrueType };
export type { Cmap };
