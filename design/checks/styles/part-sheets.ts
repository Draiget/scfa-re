// The style sheet of a part draws what the part's file promises: each answer to a choice, and each state. A selector that
// Names something else, or stands on a class the part never renders, is a misspelt one, which a browser would pass over.
import { parse, walk } from 'css-tree';
import { renderedOf } from './rendered.ts';
import type { AttributeSelector, CssNode, PseudoClassSelector, Selector } from 'css-tree';
import type { SourceFile } from '#checks/files/files.ts';
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import type { Part } from '#checks/source/parts.ts';

const SHEETS = 'web';

/** How a sheet writes each state of schema/part/states.schema.json. Each of the selectors has to be there. */
const STATES: ReadonlyMap<string, readonly string[]> = new Map([
  ['disabled', [':disabled']],
  // The browser does not call a button active that is pressed by Enter; the part says it by the attribute.
  ['pressed', [':active', '[data-pressed]']],
  ['hover', [':hover']],
  ['focus', [':focus-visible']],
  // What stands out until whoever placed the part takes the light away.
  ['lit', ['[data-lit]']],
]);

/** These only narrow another selector. */
const HELPERS = new Set([':enabled', ':not', ':is', ':where']);

const attributeText = ({ name, value }: AttributeSelector): string => {
  if (value === null) {
    return `[${name.name}]`;
  }
  return `[${name.name}=${value.type === 'String' ? value.value : value.name}]`;
};

const isAttribute = (node: CssNode): node is AttributeSelector => node.type === 'AttributeSelector';

const isPseudoClass = (node: CssNode): node is PseudoClassSelector => node.type === 'PseudoClassSelector';

const isSelector = (node: CssNode): node is Selector => node.type === 'Selector';

interface Written {
  readonly line: number;
  readonly isDrawn: boolean;
}

interface Item {
  readonly node: CssNode;
  readonly pseudo?: PseudoClassSelector;
  readonly selector?: string;
}

interface Segment {
  readonly classes: string[];
  readonly items: Item[];
}

interface WrittenSelector {
  readonly drawn: boolean;
  readonly found: Map<string, Written>;
  readonly node: CssNode;
  readonly selector: string;
}

/** One selector written in a sheet, with what it draws and where it stands. */
const recordWritten = ({ drawn, found, node, selector }: WrittenSelector): void => {
  const before = found.get(selector);
  found.set(selector, {
    isDrawn: before?.isDrawn === true || drawn,
    line: before?.line ?? node.loc?.start.line ?? 0,
  });
};

/** The compounds of a selector, cut at their combinators, each with its classes and its other items. */
const segmentsOf = (given: CssNode): readonly Segment[] => {
  if (!isSelector(given)) {
    return [];
  }
  const node = given;
  const segments: Segment[] = [{ classes: [], items: [] }];
  const current = (): Segment => segments.at(-1) ?? { classes: [], items: [] };
  for (const child of node.children) {
    if (child.type === 'Combinator') {
      segments.push({ classes: [], items: [] });
    } else if (child.type === 'ClassSelector') {
      current().classes.push(child.name);
    } else if (isAttribute(child)) {
      current().items.push({ node: child, selector: attributeText(child) });
    } else if (isPseudoClass(child)) {
      const lists =
        child.name === 'not' || child.name === 'is' || child.name === 'where' ? [...(child.children ?? [])] : [];
      if (lists.length > 0) {
        current().items.push({ node: child, pseudo: child });
      } else {
        current().items.push({ node: child, selector: `:${child.name}` });
      }
    }
  }
  return segments;
};

interface SeenSelectors {
  readonly found: Map<string, Written>;
  readonly rendered: ReadonlySet<string>;
}

interface CollectFrom {
  readonly inherited: readonly string[];
  readonly negated: boolean;
  readonly node: CssNode;
  readonly seen: SeenSelectors;
}

/** The selectors of one compound, written down against the classes that have to be rendered for them. */
const collectFrom = ({ inherited, negated, node, seen }: CollectFrom): void => {
  if (!isSelector(node)) {
    return;
  }
  const { found, rendered } = seen;
  // A compound is judged whole, in any order: every class on it, before or after the state, must be rendered.
  for (const segment of segmentsOf(node)) {
    const classes = [...inherited, ...segment.classes];
    const drawn = !negated && classes.length > 0 && classes.every((one) => rendered.has(one));
    for (const item of segment.items) {
      if (item.pseudo !== undefined) {
        const inner = item.pseudo.name === 'not' ? true : negated;
        const lists = [...(item.pseudo.children ?? [])];
        for (const one of lists.flatMap((list) => (list.type === 'SelectorList' ? [...list.children] : []))) {
          collectFrom({ inherited: classes, negated: inner, node: one, seen });
        }
      } else if (item.selector !== undefined) {
        recordWritten({ drawn, found, node: item.node, selector: item.selector });
      }
    }
  }
};

const selectorsIn = (text: string, rendered: ReadonlySet<string>): ReadonlyMap<string, Written> => {
  const found = new Map<string, Written>();
  walk(parse(text, { positions: true }), {
    enter(node: CssNode) {
      const prelude = node.type === 'Rule' ? node.prelude : undefined;
      if (prelude?.type === 'SelectorList') {
        for (const one of prelude.children) {
          collectFrom({ inherited: [], negated: false, node: one, seen: { found, rendered } });
        }
      }
    },
  });
  return found;
};

const checkSheet = (part: Part, { name, text }: SourceFile, components: readonly SourceFile[]): readonly Finding[] => {
  const rendering = components.filter(
    ({ name: file }) => file.startsWith(`${SHEETS}/${part.path}/`) && !file.endsWith('.test.tsx'),
  );
  if (rendering.length === 0) {
    return [finding(name, 'its component file is not checked; a part is drawn by the component that renders it')];
  }
  const rendered = renderedOf(rendering);
  const written = selectorsIn(text, rendered.names);
  const choices = [...part.properties].filter(([, { type }]) => type === 'choice');
  const states = [...part.states.instead, ...part.states.together].flatMap((state) => STATES.get(state) ?? []);
  // The part below draws its states; this one can add to them.
  const own = part.builtOn === undefined ? states : [];
  const needed = [
    ...choices.flatMap(([id, { answers, first }]) =>
      answers.filter((answer) => answer !== first).map((answer) => `[data-${id}=${answer}]`),
    ),
    ...own,
  ];
  const flags = [...part.properties].filter(([, { type }]) => type === 'flag').map(([id]) => `[data-${id}]`);
  const known = new Set([...needed, ...states, ...flags, ...HELPERS]);
  return [
    ...rendered.unresolved.map((file) =>
      finding(
        file,
        'takes a class by a name with no fixed set of values; allowed: a class name, or one of a fixed set',
      ),
    ),
    ...needed
      .filter((selector) => written.get(selector)?.isDrawn !== true)
      .map((selector) => finding(name, `draws no ${selector}, which ${part.document.name} names`)),
    ...[...written]
      .filter(([selector]) => !known.has(selector))
      .map(([selector, { line }]) =>
        finding(
          `${name}:${String(line)}`,
          `${selector} is nothing that ${part.document.name} names or a sheet has to draw`,
        ),
      ),
  ];
};

const checkPartSheets = (
  parts: readonly Part[],
  sheets: readonly SourceFile[],
  components: readonly SourceFile[] = sheets.filter(({ name }) => name.endsWith('.tsx') || name.endsWith('.ts')),
): readonly Finding[] =>
  parts.flatMap((part) => {
    const name = `${SHEETS}/${part.path}/${part.name}.module.css`;
    const sheet = sheets.find((one) => one.name === name);
    return sheet === undefined
      ? [finding(name, 'is missing; each part is drawn by its own sheet')]
      : checkSheet(part, sheet, components);
  });

/** The names of the tokens that the sheets take. */
const takenBySheets = (sheets: readonly SourceFile[]): ReadonlySet<string> => {
  const taken = new Set<string>();
  for (const { text } of sheets) {
    walk(parse(text), (node) => {
      if (node.type === 'Identifier' && node.name.startsWith('--')) {
        taken.add(node.name.slice(2));
      }
    });
  }
  return taken;
};

export { SHEETS, checkPartSheets, takenBySheets };
