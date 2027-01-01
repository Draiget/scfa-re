// Which forms of file the design has, and where each may stand. What stands in another form, or in another place,
// Would pass every check unread, and so would a look that stands inside a page.
import path from 'node:path';
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import type { SourceFile } from './files.ts';

/** The files that the checks read, in any folder. */
const ENDINGS = ['.css', '.html', '.json', '.jsonc', '.md', '.ts', '.tsx'];

/** The typeface, and the licence that has to lie beside it: unread by the checks, so each is allowed in its one folder alone. */
const TYPEFACE = 'source/foundations/typeface/';

/** Names that carry no ending and stand at the root of the design. */
const DOTFILES = new Set(['.gitignore', '.ignore']);

/** SVG presentation attributes: a look given on the element itself, in place of a style sheet. */
const PRESENTATION = new Set([
  'color',
  'fill',
  'fill-opacity',
  'fill-rule',
  'flood-color',
  'flood-opacity',
  'font-family',
  'font-size',
  'font-style',
  'font-weight',
  'letter-spacing',
  'lighting-color',
  'opacity',
  'stop-color',
  'stop-opacity',
  'stroke',
  'stroke-dasharray',
  'stroke-dashoffset',
  'stroke-linecap',
  'stroke-linejoin',
  'stroke-miterlimit',
  'stroke-opacity',
  'stroke-width',
  'text-anchor',
]);

/** Elements whose content is text, not markup: a `<style` there is a word, not an element. */
const RAW_TEXT = new Set(['script', 'style', 'textarea', 'title']);

interface Tag {
  readonly name: string;
  readonly attributes: ReadonlySet<string>;
}

/** Where the spaces after `at` end. */
const pastSpaces = (text: string, at: number): number => {
  let cursor = at;
  while (cursor < text.length && /\s/u.test(text[cursor] ?? '')) {
    cursor += 1;
  }
  return cursor;
};

/** Where what does not open an element ends: a comment, a declaration, or a `<` that opens nothing. */
const pastSkipped = (text: string, start: number): number | undefined => {
  if (text.startsWith('<!--', start)) {
    const end = text.indexOf('-->', start + '<!--'.length);
    return end === -1 ? text.length : end + '-->'.length;
  }
  const after = text[start + 1] ?? '';
  if (after === '!' || after === '?' || after === '/') {
    const end = text.indexOf('>', start);
    return end === -1 ? text.length : end + 1;
  }
  return /[A-Za-z]/u.test(after) ? undefined : start + 1;
};

/** The name of the element at `start`, and where it ends. */
const nameAt = (text: string, start: number): readonly [string, number] => {
  let cursor = start + 1;
  while (cursor < text.length && /[\w-]/u.test(text[cursor] ?? '')) {
    cursor += 1;
  }
  return [text.slice(start + 1, cursor).toLowerCase(), cursor];
};

/** Where the value after `=` ends: a quoted value ends at its quote, a bare one at a space or the `>` that closes. */
const pastValue = (text: string, at: number): number => {
  const cursor = pastSpaces(text, at);
  const quote = text[cursor] ?? '';
  if (quote === '"' || quote === "'") {
    const end = text.indexOf(quote, cursor + 1);
    return end === -1 ? text.length : end + 1;
  }
  let end = cursor;
  while (end < text.length && !/[\s>]/u.test(text[end] ?? '')) {
    end += 1;
  }
  return end;
};

/** One attribute at `at`: its name in lower case and where the next one begins; a name that ends nothing still moves on. */
const attributeAt = (text: string, at: number): readonly [string, number] => {
  let cursor = at;
  while (cursor < text.length && !/[\s=/>]/u.test(text[cursor] ?? '')) {
    cursor += 1;
  }
  const attribute = text.slice(at, cursor).toLowerCase();
  cursor = pastSpaces(text, cursor);
  if (text[cursor] === '=') {
    cursor = pastValue(text, cursor + 1);
  }
  return [attribute, cursor === at ? at + 1 : cursor];
};

/** The attributes of the element whose name ends at `from`, and where the element ends. */
const attributesAt = (text: string, from: number): readonly [ReadonlySet<string>, number] => {
  const attributes = new Set<string>();
  let cursor = from;
  let closed = false;
  while (cursor < text.length && !closed) {
    cursor = pastSpaces(text, cursor);
    const char = text[cursor] ?? '';
    if (char === '>') {
      closed = true;
      cursor += 1;
    } else if (char === '/' && text[cursor + 1] === '>') {
      closed = true;
      cursor += 2;
    } else if (char === '') {
      closed = true;
    } else {
      const [attribute, next] = attributeAt(text, cursor);
      if (attribute !== '') {
        attributes.add(attribute);
      }
      cursor = next;
    }
  }
  return [attributes, cursor];
};

/** One `<` of the page read: the element it opens, if any, and where reading goes on. */
const scannedAt = (
  text: string,
  lowered: string,
  at: number,
): { readonly at: number; readonly tag: Tag | undefined } | undefined => {
  const start = text.indexOf('<', at);
  if (start === -1) {
    return undefined;
  }
  const skipped = pastSkipped(text, start);
  if (skipped !== undefined) {
    return { at: skipped, tag: undefined };
  }
  const [name, afterName] = nameAt(text, start);
  const [attributes, afterTag] = attributesAt(text, afterName);
  let next = afterTag;
  if (RAW_TEXT.has(name)) {
    const close = lowered.indexOf(`</${name}`, afterTag);
    next = close === -1 ? text.length : close;
  }
  return { at: next, tag: { attributes, name } };
};

/**
 * The elements of a page as a reader of HTML takes them: comments and the content of raw-text elements are
 * not elements, and an attribute name ends where HTML ends it. Words that only look like markup stay words.
 */
const tagsIn = (text: string): readonly Tag[] => {
  const tags: Tag[] = [];
  const lowered = text.toLowerCase();
  let at = 0;
  while (at < text.length) {
    const scanned = scannedAt(text, lowered, at);
    if (scanned === undefined) {
      break;
    }
    const { at: next, tag } = scanned;
    at = next;
    if (tag !== undefined) {
      tags.push(tag);
    }
  }
  return tags;
};

const holdsLook = (text: string): boolean =>
  tagsIn(text).some(
    (tag) =>
      tag.name === 'style' || tag.attributes.has('style') || [...tag.attributes].some((one) => PRESENTATION.has(one)),
  );

const permitted = (name: string): boolean => {
  const base = path.posix.basename(name);
  return (
    ENDINGS.includes(path.extname(base)) ||
    DOTFILES.has(name) ||
    (name.startsWith(TYPEFACE) && path.extname(base) === '.ttf') ||
    name === `${TYPEFACE}OFL.txt`
  );
};

/** `pages` are the files that a browser opens. */
const checkForms = (names: readonly string[], pages: readonly SourceFile[]): readonly Finding[] => [
  ...names
    .filter((name) => !permitted(name))
    .map((name) =>
      finding(
        name,
        `no check reads this form of file at this path; allowed: ${ENDINGS.join(', ')}, .ttf in ${TYPEFACE}, ${TYPEFACE}OFL.txt, .gitignore, .ignore`,
      ),
    ),
  ...pages
    .filter(({ text }) => holdsLook(text))
    .map(({ name }) => finding(name, 'holds a look of its own; allowed: a style sheet beside the part')),
];

export { ENDINGS, checkForms };
