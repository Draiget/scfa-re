// Each form of a style given in code, and the kit's own scoped settings, judged by the configuration a contributor gets.
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { copyFile, mkdir, mkdtemp, rm, symlink, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { text } from 'node:stream/consumers';
import { describe, expect, it } from 'vitest';
import { asList, asRecord, asText } from '#checks/record.ts';
import type { UnknownRecord } from '#checks/record.ts';
import { ROOT } from '#checks/testing/planted.ts';

/** What the tool said about the planted files, and how it ended. */
interface Said {
  readonly code: number;
  readonly text: string;
}

const COMPILER = {
  compilerOptions: { lib: ['ESNext', 'DOM'], noEmit: true, types: [] },
  extends: path.join(ROOT, 'checks/settings/typescript.json'),
  include: ['.'],
};

/** Runs the tool in `cwd` and takes its words with its exit. */
const saidBy = async (bin: string, options: readonly string[], cwd: string): Promise<Said> => {
  const program = spawn(process.execPath, [path.join(ROOT, 'node_modules', bin), ...options], { cwd });
  const closed = once(program, 'close') as Promise<readonly (number | null)[]>;
  const [out, problems, [code]] = await Promise.all([text(program.stdout), text(program.stderr), closed]);
  return { code: typeof code === 'number' ? code : 1, text: `${out}${problems}` };
};

/** The line a diagnostic points at: the span of its first label, or its own line. */
const lineOfDiagnostic = (diagnostic: UnknownRecord): number => {
  const [label] = asList(diagnostic['labels']).map((one) => asRecord(one));
  const span = asRecord(label?.['span']);
  const { line } = span;
  return typeof line === 'number' ? line : 0;
};

/** What Oxlint refused as an error, as `<rule> <file>:<line>`. */
const refusedByOxlint = (answer: UnknownRecord): ReadonlySet<string> =>
  new Set(
    asList(answer['diagnostics'])
      .map((one) => asRecord(one))
      .filter(({ severity }) => severity === 'error')
      .map(
        (one) => `${asText(one['code'])} ${path.basename(asText(one['filename']))}:${String(lineOfDiagnostic(one))}`,
      ),
  );

const writeAll = async (folder: string, files: Readonly<Record<string, string>>): Promise<void> => {
  await Promise.all(
    Object.entries(files).map(async ([name, plant]) => {
      const file = path.join(folder, name);
      await mkdir(path.dirname(file), { recursive: true });
      await writeFile(file, plant);
    }),
  );
};

/** A folder of plants of its own, handed to the tool, and taken away again. */
const withPlants = async (
  files: Readonly<Record<string, string>>,
  ask: (folder: string) => Promise<Said>,
): Promise<Said> => {
  const folder = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-'));
  try {
    await writeAll(folder, files);
    return await ask(folder);
  } finally {
    await rm(folder, { recursive: true });
  }
};

/** The same plants in a folder that carries the settings themselves, so that the scoped rules of the kit apply. */
const withScoped = async (
  files: Readonly<Record<string, string>>,
  ask: (folder: string) => Promise<Said>,
): Promise<Said> => {
  const folder = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-'));
  try {
    await mkdir(path.join(folder, 'checks/settings'), { recursive: true });
    const copies = [
      ['.oxlintrc.jsonc', path.join(ROOT, '.oxlintrc.jsonc')],
      ['checks/settings/oxlint.jsonc', path.join(ROOT, 'checks/settings/oxlint.jsonc')],
      ['checks/settings/no-inline-style.config.ts', path.join(ROOT, 'checks/settings/no-inline-style.config.ts')],
    ] as const;
    await Promise.all(
      copies.map(async ([name, from]) => {
        await copyFile(from, path.join(folder, name));
      }),
    );
    // The type-aware linter is found in the tools of the design, as it is for a contributor in the repository.
    await symlink(path.join(ROOT, 'node_modules'), path.join(folder, 'node_modules'), 'junction');
    await writeAll(folder, { ...files, 'tsconfig.json': JSON.stringify(COMPILER) });
    return await ask(folder);
  } finally {
    await rm(folder, { recursive: true });
  }
};

/** Hands the folder to Oxlint under the settings that stand for every contributor. */
const askRoot = async (folder: string): Promise<Said> =>
  await saidBy('oxlint/bin/oxlint', ['--format', 'json', '--config', path.join(ROOT, '.oxlintrc.jsonc'), folder], ROOT);

/** Every expected refusal that Oxlint did not refuse at its place. */
const unheard = (said: Said, expected: readonly string[]): readonly string[] => {
  const refused = refusedByOxlint(asRecord(JSON.parse(said.text)));
  return expected.filter((one) => !refused.has(one));
};

describe('styles given in code', () => {
  it('refuses a style given through h, at each place it stands', async () => {
    expect.hasAssertions();

    const files = {
      'h-computed.test.tsx':
        "import { h } from 'preact';\nconst aa = h('p', { ['style']: { color: 'red' } }, 'x');\nexport { aa };\n",
      'h-style.test.tsx':
        "import { h } from 'preact';\nconst props = { style: { color: 'red' } };\nconst aa = h('p', { style: { color: 'red' } }, 'x');\nconst bb = h('p', props, 'y');\nexport { aa, bb };\n",
      'tsconfig.json': JSON.stringify(COMPILER),
    };
    const said = await withPlants(files, askRoot);

    expect(said.code).not.toBe(0);
    expect(
      unheard(said, [
        'scfa(no-inline-style) h-style.test.tsx:2',
        'scfa(no-inline-style) h-style.test.tsx:3',
        'scfa(no-inline-style) h-computed.test.tsx:2',
      ]),
    ).toStrictEqual([]);
  });

  it('refuses a style given through the DOM, each attribute and field at its line', async () => {
    expect.hasAssertions();

    const files = {
      'dom-attr-case.test.tsx':
        "const el = document.createElement('p');\nel.setAttribute('STYLE', 'color: red');\nexport { el };\n",
      'dom-attr.test.tsx':
        "const el = document.createElement('p');\nel.setAttribute('style', 'color: red');\nexport { el };\n",
      'dom-style.test.tsx':
        "const el = document.createElement('p');\nel.style.color = 'red';\nel.style.cssText = 'color: red';\nexport { el };\n",
      'tsconfig.json': JSON.stringify(COMPILER),
    };
    const said = await withPlants(files, askRoot);

    expect(said.code).not.toBe(0);
    expect(
      unheard(said, [
        'scfa(no-inline-style) dom-attr.test.tsx:2',
        'scfa(no-inline-style) dom-attr-case.test.tsx:2',
        'eslint(no-restricted-properties) dom-style.test.tsx:2',
        'eslint(no-restricted-properties) dom-style.test.tsx:3',
      ]),
    ).toStrictEqual([]);
  });

  it('lets a DOM write without a style and an ordinary object with a style field through', async () => {
    expect.hasAssertions();

    const files = {
      'clean.test.tsx': "const el = document.createElement('p');\nel.dataset.x = '1';\nexport { el };\n",
      'data.test.tsx': "export const data = { style: { color: 'red' } };\n",
      'tsconfig.json': JSON.stringify(COMPILER),
    };
    const said = await withPlants(files, askRoot);

    expect(said.code).toBe(0);
  });
});

describe('the scoped settings of the kit', () => {
  it('holds the boundary, the style and strictness in the web, even below a folder of a tool name', async () => {
    expect.hasAssertions();

    const files = {
      'web/components/status/chip/dist/plant-hidden.tsx': 'const bb: any = 1;\nexport { bb };\n',
      'web/components/status/chip/plant-boundary.tsx':
        "import { nothing } from '#catalogue/things.ts';\nexport { nothing };\n",
      'web/components/status/chip/plant-strict.tsx': 'const aa: any = 1;\nexport { aa };\n',
      'web/components/status/chip/plant-style.tsx':
        "import { h } from 'preact';\nconst aa = h('p', { style: { color: 'red' } }, 'x');\nexport { aa };\n",
    };
    const said = await withScoped(
      files,
      async (folder) =>
        await saidBy(
          'oxlint/bin/oxlint',
          ['--format', 'json', '--config', path.join(folder, '.oxlintrc.jsonc'), path.join(folder, 'web')],
          folder,
        ),
    );

    expect(said.code).not.toBe(0);
    expect(
      unheard(said, [
        'eslint(no-restricted-imports) plant-boundary.tsx:1',
        'scfa(no-inline-style) plant-style.tsx:2',
        'typescript(no-explicit-any) plant-strict.tsx:1',
        'typescript(no-explicit-any) plant-hidden.tsx:1',
      ]),
    ).toStrictEqual([]);
  });
});
