// Every part as the thing that draws it, by its path in the source: whoever shows all parts needs no list of its own, and a
// Part without its code refuses to compile.
import type { Part } from '#checks/source/parts.ts';
import { typeName } from './part-types.ts';

const partComponents = (parts: readonly Part[]): string =>
  [
    ...parts.map(({ name, path }) => `import { ${typeName(name)} } from '#parts/${path}/${name}.tsx';\n`),
    `\nexport const parts = {\n${parts.map(({ name, path }) => `  '${path}': ${typeName(name)},\n`).join('')}} as const;\n`,
  ].join('');

export { partComponents };
