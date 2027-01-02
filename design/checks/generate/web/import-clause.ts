// Reading one file's takings of other modules: every import and re-export clause, as written and at its line,
// With whether anything drawn is taken — a type alone draws nothing. Where a specifier resolves is told by the caller.
import type { SourceFile } from '#checks/files/files.ts';

type Token =
  | { readonly kind: 'word'; readonly line: number; readonly text: string }
  | { readonly kind: 'string'; readonly line: number; readonly text: string }
  | { readonly kind: 'punct'; readonly line: number; readonly text: string };

/** How many lines end between two places of a text. */
const newlinesIn = (text: string, from: number, to: number): number => {
  let counted = 0;
  for (const char of text.slice(from, to)) {
    if (char === '\n') {
      counted += 1;
    }
  }
  return counted;
};

/** Where a comment at `at` ends; nothing when no comment stands there. */
const pastComment = (text: string, at: number): number | undefined => {
  if (text[at] !== '/') {
    return undefined;
  }
  const next = text[at + 1] ?? '';
  if (next === '/') {
    const end = text.indexOf('\n', at);
    return end === -1 ? text.length : end;
  }
  if (next === '*') {
    const end = text.indexOf('*/', at + 2);
    return end === -1 ? text.length : end + 2;
  }
  return undefined;
};

/** What a quoted wording at `at` holds and where it ends, past its closing quote. */
const stringAt = (text: string, at: number): readonly [string, number] => {
  const quote = text[at] ?? '';
  let end = at + 1;
  while (end < text.length && text[end] !== quote) {
    end += text[end] === '\\' ? 2 : 1;
  }
  return [text.slice(at + 1, end), Math.min(end + 1, text.length)];
};

/** The word at `at` and where it ends. */
const wordAt = (text: string, at: number): readonly [string, number] => {
  let end = at + 1;
  while (end < text.length && /[\w$]/u.test(text[end] ?? '')) {
    end += 1;
  }
  return [text.slice(at, end), end];
};

interface Scanned {
  readonly at: number;
  readonly token: { readonly kind: Token['kind']; readonly text: string } | undefined;
}

/** One step of the reading at `at`: what stands there, if anything, and where reading goes on. */
const scannedAt = (text: string, at: number): Scanned => {
  const commented = pastComment(text, at);
  if (commented !== undefined) {
    return { at: commented, token: undefined };
  }
  const char = text[at] ?? '';
  if (char === '"' || char === "'" || char === '`') {
    const [inside, end] = stringAt(text, at);
    return { at: end, token: { kind: 'string', text: inside } };
  }
  if (/[A-Za-z_$]/u.test(char)) {
    const [word, end] = wordAt(text, at);
    return { at: end, token: { kind: 'word', text: word } };
  }
  if (char.trim() === '') {
    return { at: at + 1, token: undefined };
  }
  return { at: at + 1, token: { kind: 'punct', text: char } };
};

/** Words, strings and single marks of the code, each at its line. Comments fall away; what a string holds stays in its token. */
const tokensOf = (text: string): readonly Token[] => {
  const tokens: Token[] = [];
  let at = 0;
  let line = 1;
  while (at < text.length) {
    const { at: next, token: scanned } = scannedAt(text, at);
    const token = scanned === undefined ? undefined : { ...scanned, line };
    line += newlinesIn(text, at, next);
    at = next;
    if (token !== undefined) {
      tokens.push(token);
    }
  }
  return tokens;
};

interface ClauseResult {
  readonly drawn: boolean;
  readonly specifier: string;
}

interface Step {
  readonly clause: ClauseResult | undefined;
  readonly finished: boolean;
}

/** The brace depth after a token: a `{` opens, a `}` closes, anything else leaves it. */
const depthAfter = (current: Token, depth: number): number => {
  if (current.kind === 'punct' && current.text === '{') {
    return depth + 1;
  }
  return current.kind === 'punct' && current.text === '}' ? Math.max(0, depth - 1) : depth;
};

/** Whether a token standing a drawn name: a word that is not a `type` and does not follow one, or a `*`. */
const countsAsValue = (current: Token, previous: Token | undefined, typeOnly: boolean): boolean => {
  if (typeOnly) {
    return false;
  }
  if (current.kind === 'word') {
    const isTypeMark = previous?.kind === 'word' && previous.text === 'type';
    return current.text !== 'type' && !isTypeMark;
  }
  return current.kind === 'punct' && current.text === '*';
};

/** The clause from `at` on: its specifier read at `from` or standing bare, and whether a drawn name was taken. */
const scanClause = (tokens: readonly Token[], typeOnly: boolean, at: number): ClauseResult | undefined => {
  let depth = 0;
  let valueSpecifiers = 0;
  let previous: Token | undefined = tokens[at - 1];
  let index = at;
  /** One token of the clause: whether it ends the clause, and the result when it ends it with a specifier. */
  const step = (current: Token): Step => {
    if (depth === 0 && current.kind === 'word' && current.text === 'from') {
      const specifier = tokens[index + 1];
      const clause =
        specifier?.kind === 'string'
          ? { drawn: !typeOnly && valueSpecifiers > 0, specifier: specifier.text }
          : undefined;
      return { clause, finished: true };
    }
    if (depth === 0 && current.kind === 'string') {
      return { clause: { drawn: !typeOnly && valueSpecifiers > 0, specifier: current.text }, finished: true };
    }
    if (depth === 0 && current.kind === 'punct' && current.text === ';') {
      return { clause: undefined, finished: true };
    }
    depth = depthAfter(current, depth);
    if (countsAsValue(current, previous, typeOnly)) {
      valueSpecifiers += 1;
    }
    previous = current;
    return { clause: undefined, finished: false };
  };
  while (index < tokens.length) {
    const current = tokens[index];
    if (current === undefined) {
      break;
    }
    const { clause, finished } = step(current);
    if (finished) {
      return clause;
    }
    index += 1;
  }
  return undefined;
};

/** What one import or re-export clause takes: the specifier, and whether anything drawn is taken. */
const clauseOf = (tokens: readonly Token[], start: number): ClauseResult | undefined => {
  const first = tokens[start];
  if (first === undefined) {
    return undefined;
  }
  if (first.kind === 'punct' && first.text === '(') {
    const inner = tokens[start + 1];
    return inner?.kind === 'string' ? { drawn: true, specifier: inner.text } : undefined;
  }
  if (first.kind === 'string') {
    return { drawn: true, specifier: first.text };
  }
  const typeOnly = first.kind === 'word' && first.text === 'type' && tokens[start + 1]?.text !== 'from';
  return scanClause(tokens, typeOnly, typeOnly ? start + 1 : start);
};

interface Clause {
  readonly drawn: boolean;
  readonly line: number;
  readonly specifier: string;
}

/** Whether the token at `at` opens an import or re-export clause, rather than a standing `import` of a thing. */
const opensClause = (tokens: readonly Token[], at: number, token: Token): boolean =>
  token.kind === 'word' &&
  (token.text === 'import' || token.text === 'export') &&
  !(token.text === 'import' && tokens[at + 1]?.text === '.');

const clausesIn = (file: SourceFile): readonly Clause[] => {
  const tokens = tokensOf(file.text);
  const taken: Clause[] = [];
  for (const [at, token] of tokens.entries()) {
    if (opensClause(tokens, at, token)) {
      const clause = clauseOf(tokens, at + 1);
      if (clause !== undefined && clause.specifier !== '') {
        taken.push({ drawn: clause.drawn, line: token.line, specifier: clause.specifier });
      }
    }
  }
  return taken;
};

export { clausesIn, tokensOf };
export type { Clause, Token };
