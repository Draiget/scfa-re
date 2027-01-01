// The source as a generator takes it: read, and with nothing left to refuse. Only source.ts makes one.
import type { Definitions } from './definitions.ts';
import type { Contents } from './contents.ts';
import type { Document } from './text.ts';
import type { Values } from './values.ts';

interface CheckedSource extends Contents {
  readonly documents: ReadonlyMap<string, Document>;
  readonly definitions: Definitions;
  readonly values: Values;
  /** One number for everything that the source says. A generated file bears it. */
  readonly digest: string;
}

export type { CheckedSource };
