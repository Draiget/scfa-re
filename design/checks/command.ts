// The program of the checks: `check` judges the design, `generate` writes what is made from its source.
import path from 'node:path';
import { checkDesign, generateDesign } from './design.ts';
import type { Finding } from './finding.ts';
import { reportOf } from './report.ts';

const commands: ReadonlyMap<string, (root: string) => Promise<readonly Finding[]>> = new Map([
  ['check', checkDesign],
  ['generate', generateDesign],
]);

const name = process.argv[2] ?? '';
const command = commands.get(name);
if (command === undefined) {
  throw new Error(`"${name}" is no command; there are ${[...commands.keys()].join(', ')}`);
}
const found = await command(path.dirname(import.meta.dirname));
if (found.length > 0) {
  process.stderr.write(`${reportOf(found)}\n`);
  process.exitCode = 1;
}
