// An address of the preview: the page stands in its path, and behind the question mark only the options that differ from
// What is shown when nobody chose. It knows no page and no option by name.
type Options = Readonly<Record<string, string>>;

interface Address {
  /** The page below the root, such as `components/button`; empty for the start. */
  readonly path: string;
  readonly options: Options;
}

/** An option with what it can be; the first answer stands when the address says nothing. */
interface Option {
  /** Beside its answers: what somebody may write for it. */
  readonly allows?: (written: string) => boolean;
  readonly answers: readonly string[];
  /** Options that belong to the old answer, and go back to what stands when nobody chose once another is picked. */
  readonly drops?: readonly string[];
  readonly id: string;
  /** It was picked for the page that is open, and no other page takes it over. */
  readonly isOfPage?: boolean;
  /** Each answer is a step that Back undoes, and what it names may be a page of its own: `maps.filters` lies over `maps`. */
  readonly isStep?: boolean;
  /** What stands when nobody chose, if that is not the first answer. */
  readonly usual?: string;
}

/** A page opened from a file has no paths of its own, as the browser refuses them; there they stand behind this sign. */
const FROM_A_FILE = '#/';

const isFile = ({ protocol }: { readonly protocol: string }): boolean => protocol === 'file:';

const plain = (path: string): string => path.replace(/(?:^|\/)index\.html$/u, '').replaceAll(/^\/+|\/+$/gu, '');

const optionsIn = (words: URLSearchParams): Options => Object.fromEntries(words);

/** Links from before the pages had addresses: `#part=button&faction=aeon`. The name alone leads to its page. */
const oldAddress = (hash: string): Address | undefined => {
  const { part, ...options } = optionsIn(new URLSearchParams(hash.replace(/^#/u, '')));
  return part === undefined ? undefined : { options, path: part };
};

/** The page that a path names below the start; a path outside it is no page, and keeps its whole name so that it can be told. */
const below = (path: string, start: string): string => (`${path}/`.startsWith(start) ? path.slice(start.length) : path);

/** `root` is the address of the start, with a slash at its end. */
const readAddress = (href: string, root: string): Address => {
  const url = new URL(href);
  const old = oldAddress(url.hash);
  if (old !== undefined) {
    return old;
  }
  if (isFile(url)) {
    const inside = new URL(url.hash.startsWith(FROM_A_FILE) ? url.hash.slice(1) : '/', 'http://preview');
    return { options: optionsIn(inside.searchParams), path: plain(inside.pathname) };
  }
  return { options: optionsIn(url.searchParams), path: plain(below(url.pathname, new URL(root).pathname)) };
};

const usualOf = ({ answers, usual }: Option): string => usual ?? answers[0] ?? '';

const isAnswer = ({ allows, answers }: Option, written: string): boolean =>
  answers.includes(written) || allows?.(written) === true;

/** What the address does not say, or says wrongly, is what stands when nobody chose. */
const completed = (said: Options, known: readonly Option[]): Options =>
  Object.fromEntries(
    known.map((option) => {
      const written = said[option.id];
      return [option.id, written !== undefined && isAnswer(option, written) ? written : usualOf(option)];
    }),
  );

/** Options as they stand behind the path; nothing when there are none. */
const writeWords = (options: Options): string => {
  const words = new URLSearchParams(options).toString();
  return words === '' ? '' : `?${words}`;
};

/** What another page takes over from the open one. */
const takenOver = (options: Options, known: readonly Option[]): Options => {
  const own = new Set(known.filter(({ isOfPage }) => isOfPage === true).map(({ id }) => id));
  return Object.fromEntries(Object.entries(options).filter(([id]) => !own.has(id)));
};

/** Back and forward on one page change only what is open on it: what else was chosen since stays chosen. */
const arrivedAt = (arrived: Address, before: Address, known: readonly Option[]): Address => {
  if (arrived.path !== before.path) {
    return arrived;
  }
  const steps = new Set(known.filter(({ isStep }) => isStep === true).map(({ id }) => id));
  const opened = Object.fromEntries(Object.entries(arrived.options).filter(([id]) => steps.has(id)));
  return { options: { ...before.options, ...opened }, path: arrived.path };
};

const writeAddress = ({ options, path }: Address, root: string, known: readonly Option[]): string => {
  const chosen = known.flatMap((option): readonly (readonly [string, string])[] => {
    const answer = options[option.id];
    return answer === undefined || answer === usualOf(option) || !isAnswer(option, answer) ? [] : [[option.id, answer]];
  });
  const page = `${path}${writeWords(Object.fromEntries(chosen))}`;
  return isFile(new URL(root)) ? `${root}${FROM_A_FILE}${page}` : `${root}${page}`;
};

export { arrivedAt, completed, readAddress, takenOver, usualOf, writeAddress, writeWords };
export type { Address, Option, Options };
