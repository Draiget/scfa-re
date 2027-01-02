// Lets Terrazzo, the tool of the Design Tokens format, write the blocks of a style sheet from the checked source.
import { Logger, build, defineConfig, parse } from '@terrazzo/parser';
import cssPlugin from '@terrazzo/plugin-css';
import { ENTRY } from '#checks/source/definitions.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { cssValueOf } from './token-value.ts';

const FILE = 'tokens.css';

/** The folder the addresses stand in, which is nowhere: the files come from the checked source, never from the disk. */
const FOLDER = 'source/';
const BASE = 'file:///source/';

/** The path from the source folder that an address names, with slashes on every system, Windows addresses included. */
const sourceKeyOf = (address: Readonly<URL>): string => {
  const pathName = decodeURIComponent(address.pathname).replaceAll('\\', '/');
  const trimmed = pathName.replace(/^\/?[a-zA-Z]:\//u, '').replace(/^\//u, '');
  if (!trimmed.startsWith(FOLDER)) {
    throw new Error(`${address.href}: is no file of the source`);
  }
  return trimmed.slice(FOLDER.length);
};

/** The tokens that one answer gives, under the selector that stands for it. */
interface Block {
  readonly input: Readonly<Record<string, string>>;
  readonly names: readonly string[];
  readonly selector: string;
  readonly media?: string;
}

const wrapped = ({ media, selector }: Block, contents: string): string => {
  const rule = `${selector} {\n  ${contents}\n}\n`;
  return media === undefined ? rule : `@media ${media} {\n${rule}}\n`;
};

const blocksInCss = async ({ documents }: CheckedSource, blocks: readonly Block[]): Promise<string> => {
  const textOf = (file: string): string => {
    const document = documents.get(file);
    if (document === undefined) {
      throw new Error(`${file}: is no file of the source`);
    }
    return JSON.stringify(document.value);
  };
  const cwd = new URL(BASE);
  const logger = new Logger({ level: 'error' });
  const entry = new URL(ENTRY, BASE);
  const { resolver, sources } = await parse([{ filename: entry, src: textOf(sourceKeyOf(entry)) }], {
    config: defineConfig({}, { cwd }),
    logger,
    req: async (address) => await Promise.resolve(textOf(sourceKeyOf(address))),
  });
  const permutations = blocks.map((block) => ({
    include: [...block.names],
    input: { ...block.input },
    prepare: (contents: string): string => wrapped(block, contents),
  }));
  const config = defineConfig(
    { plugins: [cssPlugin({ filename: FILE, permutations, transform: cssValueOf })] },
    { cwd },
  );
  const { outputFiles } = await build(resolver.apply({}), { config, logger, resolver, sources });
  const css = outputFiles.find((one) => one.filename === FILE)?.contents;
  if (css === undefined) {
    throw new Error('Terrazzo wrote no style sheet');
  }
  return String(css);
};

export { blocksInCss, sourceKeyOf };
export type { Block };
