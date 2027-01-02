// The blocks of a style sheet worked out as a browser works them out, for the checks that read one.
import { generate, parse } from 'css-tree';
import type { CssNode } from 'css-tree';

interface SheetBlock {
  readonly declarations: ReadonlyMap<string, string>;
  readonly selector: string;
  /** Each alternative of the selector split into its compounds: a selector is read once, when the sheet is read. */
  readonly alternatives: readonly (readonly (readonly CssNode[])[])[];
}

const alternativesOf = (selector: string): readonly string[] => {
  const out: string[] = [];
  let depth = 0;
  let from = 0;
  for (let at = 0; at < selector.length; at += 1) {
    const char = selector[at] ?? '';
    if (char === '[' || char === '(') {
      depth += 1;
    } else if (char === ']' || char === ')') {
      depth -= 1;
    } else if (char === ',' && depth === 0) {
      out.push(selector.slice(from, at));
      from = at + 1;
    }
  }
  out.push(selector.slice(from));
  return out;
};

/** One selector alternative split at its combinators, each compound a list of its parts. */
const compoundsOf = (alternative: string): readonly (readonly CssNode[])[] => {
  const parsed = parse(alternative, { context: 'selector' });
  const compounds: CssNode[][] = [[]];
  for (const child of parsed.type === 'Selector' ? parsed.children.toArray() : []) {
    if (child.type === 'Combinator') {
      compounds.push([]);
    } else {
      compounds.at(-1)?.push(child);
    }
  }
  return compounds;
};

/** The blocks of the sheet outside media queries, in their order. */
const blocksIn = (sheet: string): readonly SheetBlock[] => {
  const blocks: SheetBlock[] = [];
  const visit = (node: CssNode): void => {
    if (node.type === 'Atrule') {
      return;
    }
    if (node.type === 'Rule') {
      const declarations = new Map<string, string>();
      for (const child of node.block.children) {
        if (child.type === 'Declaration') {
          declarations.set(child.property, generate(child.value));
        }
      }
      const selector = generate(node.prelude);
      blocks.push({
        alternatives: alternativesOf(selector).map((one) => compoundsOf(one.trim())),
        declarations,
        selector,
      });
      return;
    }
    for (const child of ('children' in node ? node.children?.toArray() : undefined) ?? []) {
      visit(child);
    }
  };
  visit(parse(sheet));
  return blocks;
};

type Attributes = Readonly<Record<string, string>>;

/** One compound of a selector against one element: attributes, the root, and a negation of either. */
const matchesCompound = (compound: readonly CssNode[], attrs: Attributes, isRoot: boolean): boolean =>
  compound.every((part) => {
    if (part.type === 'AttributeSelector') {
      const { name } = part.name;
      const expected = part.value;
      const wanted = expected?.type === 'String' ? expected.value : undefined;
      return wanted === undefined ? attrs[name] !== undefined : attrs[name] === wanted;
    }
    if (part.type === 'PseudoClassSelector') {
      if (part.name === 'root') {
        return isRoot;
      }
      if (part.name === 'not') {
        const inner = (part.children?.toArray() ?? []).flatMap((list) =>
          list.type === 'SelectorList' ? list.children.toArray() : [list],
        );
        const innerNodes = inner.flatMap((one) => (one.type === 'Selector' ? one.children.toArray() : [one]));
        return !matchesCompound(innerNodes, attrs, isRoot);
      }
      return true;
    }
    if (part.type === 'ClassSelector') {
      return (attrs['class'] ?? '').split(' ').includes(part.name);
    }
    return true;
  });

/** The compounds of one alternative against the first `limit` elements of a chain, root first. */
const matchesCompounds = (
  compounds: readonly (readonly CssNode[])[],
  chain: readonly Attributes[],
  limit: number,
): boolean => {
  let before = limit;
  for (let index = compounds.length - 1; index >= 0; index -= 1) {
    const compound = compounds[index] ?? [];
    let found = -1;
    for (let at = before - 1; at >= 0; at -= 1) {
      if (matchesCompound(compound, chain[at] ?? {}, at === 0)) {
        found = at;
        break;
      }
    }
    if (found === -1) {
      return false;
    }
    before = found;
  }
  return true;
};

interface ResolveWith {
  readonly inherited: ReadonlyMap<string, string>;
  readonly own: ReadonlyMap<string, string>;
  readonly raw: string;
  /** The names on the way down to this value; a name is taken out again on the way back up. */
  readonly seen: Set<string>;
}

/** A value with its names worked out: each name in it is the value at this element, unless it was already seen. */
const resolveValue = ({ inherited, own, raw, seen }: ResolveWith): string => {
  if (!raw.includes('var(')) {
    return raw;
  }
  return raw.replaceAll(/var\(\s*(?<name>--[\w-]+)\s*\)/gu, (_all, name: string) => {
    if (seen.has(name)) {
      return `var(${name})`;
    }
    const next = own.get(name) ?? inherited.get(name);
    if (next === undefined) {
      return `var(${name})`;
    }
    seen.add(name);
    const resolved = resolveValue({ inherited, own, raw: next, seen });
    seen.delete(name);
    return resolved;
  });
};

/**
 * The custom properties at the last element of the chain, worked out as a browser works them out:
 * each element takes the blocks that match it, in order, and a name in a value is the value at that element.
 */
const computedAt = (blocks: readonly SheetBlock[], chain: readonly Attributes[]): ReadonlyMap<string, string> => {
  let inherited = new Map<string, string>();
  for (let depth = 0; depth < chain.length; depth += 1) {
    const own = new Map<string, string>();
    for (const block of blocks) {
      if (block.alternatives.some((compounds) => matchesCompounds(compounds, chain, depth + 1))) {
        for (const [name, value] of block.declarations) {
          own.set(name, value);
        }
      }
    }
    const resolved = new Map(inherited);
    const seen = new Set<string>();
    for (const [name, value] of own) {
      seen.clear();
      seen.add(name);
      resolved.set(name, resolveValue({ inherited, own, raw: value, seen }));
    }
    inherited = resolved;
  }
  return inherited;
};

export { blocksIn, computedAt };
