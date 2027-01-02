// No file excuses itself from a rule by a comment. A rule that cannot hold somewhere is off in the settings, where its
// Reason stands beside it and everybody sees all of them together.
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import type { SourceFile } from './files.ts';

/** How the tools read it: the word stands first in the comment. What begins right after a quote is a text. */
const EXCEPTION =
  /(?<!['"`])(?:\/\/|\/\*+|<!--)\s*(?<word>(?:oxlint|eslint)-disable|biome-ignore|@ts-(?:expect|ignore|nocheck))/gu;

const checkExceptions = (files: readonly SourceFile[]): readonly Finding[] =>
  files.flatMap(({ name, text }) =>
    [...text.matchAll(EXCEPTION)].map(({ groups, index }) =>
      finding(
        `${name}:${String(text.slice(0, index).split('\n').length)}`,
        `${groups?.['word'] ?? ''} switches a rule off; allowed: a cure, or an entry with its reason in checks/settings`,
      ),
    ),
  );

export { checkExceptions };
