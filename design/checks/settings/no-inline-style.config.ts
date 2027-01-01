// A style given in code, not in a style sheet: as a field of the properties handed to `h` or `createElement`,
// Or written through the DOM. A `style` field of an ordinary object that nobody hands to an element is data.
interface KeyNode {
  readonly name?: unknown;
  readonly type?: string;
  readonly value?: unknown;
}

interface NodeLike {
  readonly arguments?: readonly (NodeLike | undefined)[];
  readonly value?: unknown;
  readonly callee?: { readonly name?: unknown; readonly property?: KeyNode };
  readonly computed?: boolean;
  readonly id?: KeyNode;
  readonly init?: NodeLike | null;
  readonly key?: KeyNode;
  readonly name?: unknown;
  readonly properties?: readonly NodeLike[];
  readonly type: string;
}

interface Problem {
  readonly message: string;
  readonly node: NodeLike;
}

interface ContextLike {
  readonly report: (problem: Problem) => void;
}

interface Visitors {
  readonly CallExpression: (node: NodeLike) => void;
  readonly VariableDeclarator: (node: NodeLike) => void;
}

const MESSAGE = 'a style given here; how something looks stands in its style sheet alone, made of the tokens';

/** The name a key stands under: a word, or a text in brackets. A computed name that is no text gives none. */
const keyName = (key: KeyNode | undefined, computed: boolean): string | undefined => {
  if (key === undefined) {
    return undefined;
  }
  if (key.type === 'Literal' && typeof key.value === 'string') {
    return key.value;
  }
  return !computed && typeof key.name === 'string' ? key.name : undefined;
};

const stylePropertiesOf = (object: NodeLike | undefined): readonly NodeLike[] =>
  object?.properties?.filter((one) => keyName(one.key, one.computed === true) === 'style') ?? [];

/** A style written by `setAttribute`: the attribute it names is `style`, under the place that method reads it. */
const reportStyleAttribute = (context: ContextLike, node: NodeLike, method: string): void => {
  const at = method === 'setattributens' ? 1 : 0;
  const first = (node.arguments ?? []).at(at);
  if (first?.type === 'Literal' && typeof first.value === 'string' && first.value.toLowerCase() === 'style') {
    context.report({ message: MESSAGE, node });
  }
};

/** The name a call is made under: its own name, or the method it is called by when that is how a part is made. */
const calleeNameOf = (node: NodeLike, method: string | undefined): string | undefined => {
  if (typeof node.callee?.name === 'string') {
    return node.callee.name;
  }
  return method === 'createelement' || method === 'jsx' || method === 'jsxs' ? method : undefined;
};

const create = (context: ContextLike): Visitors => {
  const held = new Map<string, readonly NodeLike[]>();
  const reportProperties = (properties: readonly NodeLike[]): void => {
    for (const property of properties) {
      context.report({ message: MESSAGE, node: property });
    }
  };
  return {
    CallExpression(node: NodeLike): void {
      const method = keyName(node.callee?.property, false)?.toLowerCase();
      if (method === 'setattribute' || method === 'setattributens') {
        reportStyleAttribute(context, node, method);
        return;
      }
      const calleeName = calleeNameOf(node, method);
      if (calleeName !== 'h' && calleeName !== 'createelement' && calleeName !== 'jsx' && calleeName !== 'jsxs') {
        return;
      }
      const [, props] = node.arguments ?? [];
      if (props === undefined) {
        return;
      }
      if (props.type === 'ObjectExpression') {
        reportProperties(stylePropertiesOf(props));
      } else if (props.type === 'Identifier' && typeof props.name === 'string') {
        reportProperties(held.get(props.name) ?? []);
      }
    },
    VariableDeclarator(node: NodeLike): void {
      const { id } = node;
      if (node.init?.type === 'ObjectExpression' && typeof id?.name === 'string') {
        held.set(id.name, stylePropertiesOf(node.init));
      }
    },
  };
};

const plugin = { rules: { 'no-inline-style': { create } } };

export default plugin;
