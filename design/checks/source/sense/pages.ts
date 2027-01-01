// Gate 4, pages: what a page names is there, and every page is reached from the first one.
import type { Finding } from '#checks/finding.ts';
import { finding } from '#checks/finding.ts';
import type { Page } from '#checks/source/pages.ts';
import { refuse } from '#checks/source/refusal.ts';

interface Known {
  readonly pages: ReadonlyMap<string, Page>;
  /** The paths of the parts, such as `components/actions/button`. */
  readonly parts: ReadonlySet<string>;
  readonly texts: ReadonlySet<string>;
}

const A_PAGE = 'the name of a file below screens/';

/** Whether the way from a page to the one before it comes to an end, and does not come back to a page it has passed. */
const comesToAnEnd = (page: Page, pages: ReadonlyMap<string, Page>): boolean => {
  const passed = new Set<string>();
  let at: Page | undefined = page;
  while (at !== undefined && !passed.has(at.id)) {
    passed.add(at.id);
    at = at.from === undefined ? undefined : pages.get(at.from);
  }
  return at === undefined;
};

const checkWay = (page: Page, pages: ReadonlyMap<string, Page>): readonly Finding[] => {
  const { document, from, openedBy } = page;
  if (from !== undefined && !pages.has(from)) {
    return [refuse({ allowed: A_PAGE, document, keys: ['from'] })];
  }
  if (!comesToAnEnd(page, pages)) {
    return [refuse({ allowed: 'a page that is not reached from this one', document, keys: ['from'] })];
  }
  return (from === undefined) === (openedBy === '')
    ? []
    : [refuse({ allowed: 'what the player presses on the page before it', document, keys: ['opened-by'] })];
};

/** What a player sees has a look, which is decided or not; a section only gathers, and has none. */
const checkLook = ({ designed, document, kind }: Page): readonly Finding[] => {
  if (kind === 'section') {
    return designed === undefined
      ? []
      : [refuse({ allowed: 'nothing: a section has no look', document, keys: ['designed'] })];
  }
  return designed === undefined
    ? [refuse({ allowed: 'true or false: whether its look is decided', document, keys: ['designed'] })]
    : [];
};

const checkNames = (page: Page, { pages, parts, texts }: Known): readonly Finding[] => {
  const { document, leadsTo } = page;
  const unknown = (key: 'parts' | 'words', known: ReadonlySet<string>, allowed: string): readonly Finding[] =>
    page[key].flatMap((name, index) =>
      known.has(name) ? [] : [refuse({ allowed, document, keys: [key, String(index)] })],
    );
  return [
    ...unknown('parts', parts, 'a part: the path of a file below its level/group/ folder'),
    ...unknown('words', texts, 'a file below foundations/words/ and a key in it'),
    ...leadsTo.flatMap(({ to }) =>
      pages.has(to) ? [] : [refuse({ allowed: A_PAGE, document, keys: ['leads-to', to] })],
    ),
  ];
};

/** Exactly one page stands without a page before it: none, and the tree has no root; two, and one stands beside it. */
const checkStart = (pages: readonly Page[]): readonly Finding[] => {
  if (pages.length === 0) {
    return [finding('source/screens', 'no page stands there; allowed: exactly one page without from')];
  }
  const roots = pages.filter(({ from }) => from === undefined);
  if (roots.length === 0) {
    const [first] = pages;
    return first === undefined
      ? []
      : [refuse({ allowed: 'one page alone without from', document: first.document, keys: ['from'] })];
  }
  return roots
    .slice(1)
    .map(({ document }) => refuse({ allowed: `${A_PAGE}; one page alone has none`, document, keys: ['from'] }));
};

/** Two page files of one name in two sections give one address for two pages; each file is named. */
const checkUnique = (all: readonly Page[]): readonly Finding[] =>
  [...Map.groupBy(all, ({ id }) => id).values()]
    .filter((own) => own.length > 1)
    .flatMap((own) =>
      own.map((page) =>
        refuse({
          allowed: `a page name that no other page bears; the name ${page.id} stands in ${own
            .filter((other) => other !== page)
            .map(({ document }) => document.name)
            .join(', ')} too`,
          document: page.document,
          keys: ['$description'],
        }),
      ),
    );

const checkPages = (all: readonly Page[], known: Omit<Known, 'pages'>): readonly Finding[] => {
  const pages = new Map(all.map((page) => [page.id, page]));
  return [
    ...checkUnique(all),
    ...checkStart(all),
    ...all.flatMap((page) => [...checkWay(page, pages), ...checkLook(page), ...checkNames(page, { ...known, pages })]),
  ];
};

export { checkPages };
