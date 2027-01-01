// The checksum of plain data, which a reader works out again from what its own Lua made of the file.
import { isList, isTable } from './lua.ts';
import type { Plain } from './lua.ts';

const HEX_BASE = 16;
const DIGITS = 16;
const NUMBER_BYTES = 4;
const NUMBER_DIGITS = 8;

/**
 * A number by the bits that the game's Lua holds of it, in hex: that Lua counts in numbers of 32 bits, so 0.1 of the file
 * is there not the 0.1 of a number of 64 bits. Zero stands by the bits of positive zero, which is what a file holds for it.
 */
const bitsOf = (value: number): string => {
  const view = new DataView(new ArrayBuffer(NUMBER_BYTES));
  view.setFloat32(0, value === 0 ? 0 : value);
  return view.getUint32(0).toString(HEX_BASE).padStart(NUMBER_DIGITS, '0');
};

/** Every value with the way to it and the kind beside it: the keys of a table in the order of their bytes, a list by its numbers from 1, an empty table by a line of its own. */
const linesOf = (value: Plain, way = ''): readonly string[] => {
  if (isList(value)) {
    return value.length === 0
      ? [`${way}={}\n`]
      : value.flatMap((one, index) => linesOf(one, `${way}/${String(index + 1)}`));
  }
  if (isTable(value)) {
    const keys = Object.keys(value).toSorted();
    return keys.length === 0
      ? [`${way}={}\n`]
      : keys.flatMap((key) => linesOf(value[key] ?? '', `${way}/${JSON.stringify(key)}`));
  }
  if (typeof value === 'number') {
    return [`${way}=n:${bitsOf(value)}\n`];
  }
  if (typeof value === 'boolean') {
    return [`${way}=b:${String(value)}\n`];
  }
  return [`${way}=s:${JSON.stringify(value)}\n`];
};

const FNV_START = 14_695_981_039_346_656_037n;
const FNV_PRIME = 1_099_511_628_211n;
const BITS = 64;

/** FNV-1a with 64 bits over the lines, in 16 digits: a few lines in any language, enough to show a difference. */
const checksumOf = (value: Plain): string => {
  let sum = FNV_START;
  for (const byte of new TextEncoder().encode(linesOf(value).join(''))) {
    sum = BigInt.asUintN(BITS, (sum ^ BigInt(byte)) * FNV_PRIME);
  }
  return sum.toString(HEX_BASE).padStart(DIGITS, '0');
};

export { checksumOf };
