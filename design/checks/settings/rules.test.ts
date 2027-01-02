// A planted mistake for each group of rules: a group that a later setting switches off is missing here at once.
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtemp, rm, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { text } from 'node:stream/consumers';
import { describe, expect, it } from 'vitest';
import { asList, asRecord, asText } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';
import { ROOT } from '#checks/testing/planted.ts';

type Plants = Readonly<Record<string, string>>;

/** What the tool said about the planted files, and how it ended. */
interface Said {
  readonly code: number;
  readonly text: string;
}

/** Runs the tool in `cwd` and takes its words with its exit. */
const saidBy = async (bin: string, options: readonly string[], cwd: string): Promise<Said> => {
  const program = spawn(process.execPath, [path.join(ROOT, 'node_modules', bin), ...options], { cwd });
  const closed = once(program, 'close') as Promise<readonly (number | null)[]>;
  const [out, problems, [code]] = await Promise.all([text(program.stdout), text(program.stderr), closed]);
  return { code: typeof code === 'number' ? code : 1, text: `${out}${problems}` };
};

/** Writes the plants into a folder of their own, hands it to the tool, and takes the folder away. */
const withPlants = async (plants: Plants, ask: (folder: string) => Promise<Said>): Promise<Said> => {
  const folder = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-'));
  try {
    await Promise.all(
      Object.entries(plants).map(async ([name, plant]) => {
        await writeFile(path.join(folder, name), plant);
      }),
    );
    return await ask(folder);
  } finally {
    await rm(folder, { recursive: true });
  }
};

const COMPILER = {
  compilerOptions: { lib: ['ESNext', 'DOM'], noEmit: true, types: [] },
  extends: path.join(ROOT, 'checks/settings/typescript.json'),
  include: ['.'],
};

/** Each rule stands for its group: a plugin of Oxlint, or one of its categories. */
const OXLINT: Plants = {
  'eslint(eqeqeq)': 'const same = (a: string, b: string): boolean => a == b;\nexport { same };\n',
  'eslint(no-debugger)': 'debugger;\n',
  'eslint(no-shadow)': 'const a = 1;\nconst f = (a: number): number => a;\nexport { a, f };\n',
  'eslint(no-useless-assignment)':
    'const f = (): number => {\n  let a = 1;\n  a = 2;\n  return a;\n};\nexport { f };\n',
  'import(no-default-export)': 'export default 1;\n',
  'jsdoc(check-tag-names)': '/** @nothing that is known */\nconst a = 1;\nexport { a };\n',
  'jsx-a11y(alt-text)': 'const a = <img src="a.png" />;\nexport { a };\n',
  'node(no-process-env)': 'const a = process.env.HOME;\nexport { a };\n',
  'oxc(no-accumulating-spread)':
    'const a = (all: string[]): object => all.reduce((sum, one) => ({ ...sum, [one]: 1 }), {});\nexport { a };\n',
  'promise(prefer-await-to-then)': 'const a = Promise.resolve(1).then(String);\nexport { a };\n',
  'react(jsx-key)': 'const a = [1].map((one) => <i>{one}</i>);\nexport { a };\n',
  'react-perf(jsx-no-new-function-as-prop)': 'const A = () => <i onClick={() => 1} />;\nexport { A };\n',
  'scfa(no-inline-style)':
    "import { h } from 'preact';\nconst a = h('p', { style: { color: 'red' } }, 'x');\nconst el = document.createElement('p');\nel.setAttribute('style', 'color: red');\nexport { a, el };\n",
  'typescript(no-explicit-any)': 'const a: any = 1;\nexport { a };\n',
  'typescript(no-floating-promises)': 'const a = async (): Promise<number> => await Promise.resolve(1);\na();\n',
  'unicorn(no-null)': 'const a = null;\nexport { a };\n',
  'vitest(no-focused-tests)': "import { it } from 'vitest';\nit.only('a', () => 1);\n",
};

const BIOME: Plants = {
  'a11y/useGenericFontNames': '.a {\n  font-family: Arial;\n}\n',
  'complexity/noImportantStyles': '.a {\n  color: red !important;\n}\n',
  'correctness/noUnknownProperty': '.a {\n  colour: red;\n}\n',
  'nursery/noInvalidPropertyInitValue':
    '@property --a {\n  syntax: "<length>";\n  inherits: false;\n  initial-value: red;\n}\n',
  'style/noDescendingSpecificity': '.a .b {\n  color: red;\n}\n\n.b {\n  color: blue;\n}\n',
  'suspicious/noDuplicateProperties': '.a {\n  color: red;\n  color: blue;\n}\n',
};

/** What a style sheet cannot do wrong. */
const PAGES: Plants = {
  'performance/noSyncScripts': '<script src="a.js"></script>\n',
  'security/noScriptUrl': '<a href="javascript:a()">words</a>\n',
};

const COMPILED: Plants = {
  TS2322: 'const a: string = [""][0];\nexport { a };\n',
  TS6133: 'const a = 1;\nexport {};\n',
  TS7006: 'const a = (b) => b;\nexport { a };\n',
};

/** The name of a rule as the name of a file. */
const nameOf = (rule: string, ending: string): string => `${rule.replaceAll(/\W+/gu, '-').toLowerCase()}${ending}`;

const filed = (plants: Plants, ending: string): Plants =>
  Object.fromEntries(Object.entries(plants).map(([rule, plant]) => [nameOf(rule, ending), plant]));

/** What Oxlint refused as an error, as `<rule> <file>`. It is asked for data: its text differs from one terminal to another. */
const refusedByOxlint = (answer: UnknownRecord): ReadonlySet<string> =>
  new Set(
    asList(answer['diagnostics'])
      .map((one) => asRecord(one))
      .filter(({ severity }) => severity === 'error')
      .map(({ code, filename }) => `${asText(code)} ${path.basename(asText(filename))}`),
  );

/** Every plant that Oxlint did not refuse at its place, as an error. */
const unheardByOxlint = (plants: Plants, ending: string, said: string): readonly string[] => {
  const refused = refusedByOxlint(asRecord(JSON.parse(said)));
  return Object.keys(plants).filter((rule) => !refused.has(`${rule} ${nameOf(rule, ending)}`));
};

/** Hands the folder to Oxlint under the settings that stand for every contributor. */
const askOxlint = async (folder: string): Promise<Said> =>
  await saidBy('oxlint/bin/oxlint', ['--format', 'json', '--config', path.join(ROOT, '.oxlintrc.jsonc'), folder], ROOT);

/** Every plant that Biome did not refuse at its place. */
const unheardByBiome = (plants: Plants, ending: string, said: string): readonly string[] =>
  Object.keys(plants).filter((rule) => {
    const at = new RegExp(`${RegExp.escape(nameOf(rule, ending))}:\\d+:\\d+ lint/${RegExp.escape(rule)}`, 'u');
    return !at.test(said);
  });

/** Every compiler error that was not refused at its place. */
const unheardByCompiler = (plants: Plants, ending: string, said: string): readonly string[] =>
  Object.keys(plants).filter((rule) => !said.includes(rule) || !said.includes(`${nameOf(rule, ending)}(`));

describe('the rules', () => {
  it('has every group of Oxlint on, through the configuration a contributor gets', async () => {
    expect.hasAssertions();

    const files = { ...filed(OXLINT, '.test.tsx'), 'tsconfig.json': JSON.stringify(COMPILER) };
    const said = await withPlants(files, askOxlint);

    expect(said.code).not.toBe(0);
    expect(unheardByOxlint(OXLINT, '.test.tsx', said.text)).toStrictEqual([]);
  });

  it('lets a clean file stand under the same Oxlint configuration', async () => {
    expect.hasAssertions();

    const files = { 'clean.test.tsx': 'const ok = 1;\nexport { ok };\n', 'tsconfig.json': JSON.stringify(COMPILER) };
    const said = await withPlants(files, askOxlint);

    expect(said.code).toBe(0);
  });

  it('has every group of Biome on', async () => {
    expect.hasAssertions();

    const said = await withPlants(
      { ...filed(BIOME, '.css'), ...filed(PAGES, '.html') },
      async (folder) =>
        await saidBy(
          '@biomejs/biome/bin/biome',
          ['lint', '--config-path', ROOT, '--max-diagnostics=none', folder],
          folder,
        ),
    );

    expect(said.code).not.toBe(0);
    expect([...unheardByBiome(BIOME, '.css', said.text), ...unheardByBiome(PAGES, '.html', said.text)]).toStrictEqual(
      [],
    );
  });

  it('has the compiler as strict as it can be', async () => {
    expect.hasAssertions();

    const files = { ...filed(COMPILED, '.ts'), 'tsconfig.json': JSON.stringify(COMPILER) };
    const said = await withPlants(files, async (folder) => await saidBy('typescript/bin/tsc', ['-p', '.'], folder));

    expect(said.code).not.toBe(0);
    expect(unheardByCompiler(COMPILED, '.ts', said.text)).toStrictEqual([]);
  });
});
