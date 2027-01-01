// A glob that names one file finds nothing where the file is missing, and nobody hears of it. An import of the same file
// Stops the build and names it.
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import type { SourceFile } from './files.ts';

const GLOB = /import\.meta\.glob(?:<[^(]*>)?\(\s*(?<patterns>\[[^\]]*\]|'[^']*')/gu;
const PATTERN = /'(?<pattern>[^']*)'/gu;
/** The signs by which a pattern can stand for more files than one. */
const MANY = /[*?{[]/u;

/** Over the files that Vite builds: nothing else has such a glob. */
const checkSingleGlobs = (files: readonly SourceFile[]): readonly Finding[] =>
  files.flatMap(({ name, text }) =>
    [...text.matchAll(GLOB)]
      .flatMap(({ groups }) => [...(groups?.['patterns'] ?? '').matchAll(PATTERN)])
      .map(({ groups }) => groups?.['pattern'] ?? '')
      .filter((pattern) => !MANY.test(pattern))
      .map((pattern) => finding(name, `a glob of the one file ${pattern} is silent where it is missing: import it`)),
  );

export { checkSingleGlobs };
