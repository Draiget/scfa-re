// What a file says about itself in its first sentence. The maps of the folders are made from it, so it has to stand there.
import path from 'node:path';
import { asRecord } from '#checks/record.ts';
import type { SourceFile } from './files.ts';

const COMMENT = /^\/\/ (?<says>(?:.*\n(?:\/\/ .*\n)*))/u;
const STYLE_COMMENT = /^\/\*\s*(?<says>[\s\S]*?)\*\//u;
/** Settings begin with their schema, and say what they hold in the first comment. */
const SETTING_COMMENT = /^\s*\/\/ (?<says>.*(?:\n\s*\/\/ .*)*)/mu;

const inJson = (text: string): string => {
  const value = asRecord(JSON.parse(text));
  const says = value['$description'] ?? value['description'];
  return typeof says === 'string' ? says : '';
};

const inComment =
  (form: RegExp) =>
  (text: string): string =>
    (form.exec(text)?.groups?.['says'] ?? '').replaceAll(/\s*\n\s*(?:\/\/ ?|\* ?)?/gu, ' ').trim();

/** A page says it in its title. */
const PAGE_TITLE = /<title>(?<says>[^<]*)<\/title>/u;

const READERS: ReadonlyMap<string, (text: string) => string> = new Map([
  ['.css', inComment(STYLE_COMMENT)],
  ['.json', inJson],
  ['.html', inComment(PAGE_TITLE)],
  ['.jsonc', inComment(SETTING_COMMENT)],
  ['.ts', inComment(COMMENT)],
  ['.tsx', inComment(COMMENT)],
]);

/** The first sentence; nothing when the file does not say what it holds. */
const topicOf = ({ name, text }: SourceFile): string => {
  const says = READERS.get(path.extname(name))?.(text) ?? '';
  return /^.*?(?=[.:] |[.]?$)/u.exec(says)?.[0] ?? '';
};

export { topicOf };
