// The classes a part renders, from the files that render it: each name it takes, and each name a computed
// Taking can give from a fixed set. A computed taking with no fixed set is named, never assumed.
import type { SourceFile } from '#checks/files/files.ts';

const escaped = (text: string): string => text.replaceAll(/[.*+?^${}()|[\]\\]/gu, String.raw`\$&`);

interface Rendered {
  readonly names: ReadonlySet<string>;
  /** The files in which a class is taken by a name with no fixed set of values. */
  readonly unresolved: readonly string[];
}

const stringsIn = (inside: string): readonly string[] =>
  [...inside.matchAll(/'(?<single>[^']*)'|"(?<double>[^"]*)"/gu)].flatMap((one) => {
    const value = one.groups?.['single'] ?? one.groups?.['double'];
    return value === undefined ? [] : [value];
  });

/** What the first group of a pattern holds in a text; nothing when the pattern stands nowhere there. */
const firstGroupOf = (pattern: RegExp, text: string): string | undefined => pattern.exec(text)?.[1];

/** The patterns that find the arrays a name walks in a text, by the name it walks. */
const walkingPatterns = (word: string): readonly RegExp[] => [
  new RegExp(`([A-Za-z_$][\\w$]*)\\.map\\(\\s*\\(?\\s*${word}\\b`, 'gu'),
  new RegExp(`for\\s*\\(\\s*(?:const|let|var)\\s+${word}\\s+of\\s+([A-Za-z_$][\\w$]*)`, 'gu'),
];

/** The values a name can hold in these files: a fixed array or text beside it, the elements of such an array it walks, or a union of its type. */
const valuesOfName = (name: string, texts: readonly string[]): ReadonlySet<string> | undefined => {
  const word = escaped(name);
  /** The values this name takes from an array it walks in one of these texts. */
  const walkedValues = (text: string): ReadonlySet<string> | undefined => {
    for (const pattern of walkingPatterns(word)) {
      for (const match of text.matchAll(pattern)) {
        const [, source] = match;
        if (source !== undefined && source !== name) {
          const values = valuesOfName(source, texts);
          if (values !== undefined) {
            return values;
          }
        }
      }
    }
    return undefined;
  };
  for (const text of texts) {
    const inArray = firstGroupOf(new RegExp(`(?:const|let|var)\\s+${word}\\b[^=\\n]*=\\s*\\[([^\\]]*)\\]`, 'gu'), text);
    if (inArray !== undefined) {
      return new Set(stringsIn(inArray));
    }
    const single = new RegExp(`(?:const|let|var)\\s+${word}\\b[^=\\n]*=\\s*(?:'([^']*)'|"([^"]*)")`, 'gu');
    const singleMatch = single.exec(text);
    const singleValue = singleMatch?.[1] ?? singleMatch?.[2];
    if (singleValue !== undefined) {
      return new Set([singleValue]);
    }
    const walked = walkedValues(text);
    if (walked !== undefined) {
      return walked;
    }
    const inUnion = firstGroupOf(new RegExp(`\\b${word}\\s*\\??\\s*:\\s*('[^']+'(?:\\s*\\|\\s*'[^']+')*)`, 'gu'), text);
    if (inUnion !== undefined) {
      return new Set(stringsIn(inUnion));
    }
  }
  return undefined;
};

/** The classes a computed taking can give: a fixed set of names, or none when the name has none. */
const computedOf = (expression: string, texts: readonly string[]): ReadonlySet<string> | undefined => {
  const trimmed = expression.trim();
  const ternary =
    /^(?:[^?]*\?\s*)?'(?<one>[^']*)'\s*:\s*'(?<two>[^']*)'$|^(?:[^?]*\?\s*)?"(?<tone>[^"]*)"\s*:\s*"(?<ttwo>[^"]*)"$/u.exec(
      trimmed,
    );
  if (ternary !== null) {
    const values = [
      ternary.groups?.['one'] ?? ternary.groups?.['tone'],
      ternary.groups?.['two'] ?? ternary.groups?.['ttwo'],
    ];
    return new Set(values.filter((one): one is string => one !== undefined));
  }
  const identifier = /^(?<name>[A-Za-z_$][\w$]*)(?:\[[^\]]*\])?$/u.exec(trimmed);
  const found = identifier?.groups?.['name'];
  return found === undefined ? undefined : valuesOfName(found, texts);
};

interface MatchFound {
  readonly groups: Readonly<Record<string, string | undefined>> | undefined;
  readonly texts: readonly string[];
}

interface MatchResult {
  /** The classes this taking names, or can give from a fixed set; none when the taking is unresolved. */
  readonly names: readonly string[];
  /** Whether this taking names a class by a name with no fixed set of values. */
  readonly unresolved: boolean;
}

/** One taking of a class by a sheet's name: the class it names, the set it can give, or unresolved. */
const recordMatch = ({ groups, texts }: MatchFound): MatchResult => {
  const nameOf = groups?.['dotted'] ?? groups?.['single'] ?? groups?.['double'];
  if (nameOf !== undefined) {
    return { names: [nameOf], unresolved: false };
  }
  const values = computedOf(groups?.['computed'] ?? '', texts);
  return values === undefined ? { names: [], unresolved: true } : { names: [...values], unresolved: false };
};

/**
 * The classes the part renders, from the files that render it: each `styles.frame` and `styles['frame']` it names,
 * and each name a computed taking can give from a fixed set. A computed taking with no fixed set is named in
 * `unresolved`, so that no class is ever assumed rendered.
 */
const renderedOf = (rendering: readonly SourceFile[]): Rendered => {
  const texts = rendering.map(({ text }) => text);
  const rendered = new Set<string>();
  const unresolved = new Set<string>();
  for (const { name, text } of rendering) {
    const bindings = [
      ...text.matchAll(/import\s+(?<binding>[A-Za-z_$][\w$]*)\s+from\s+'[^']*\.module\.css'/gu),
    ].flatMap((one) => (one.groups?.['binding'] === undefined ? [] : [one.groups['binding']]));
    for (const binding of bindings) {
      const access = new RegExp(
        `${escaped(binding)}(?:\\.(?<dotted>[A-Za-z_$][\\w$]*)|\\[\\s*'(?<single>[^']+)'\\s*\\]|\\[\\s*"(?<double>[^"]+)"\\s*\\]|\\[\\s*(?<computed>[^\\]]+?)\\s*\\])`,
        'gu',
      );
      for (const match of text.matchAll(access)) {
        const result = recordMatch({ groups: match.groups, texts });
        for (const one of result.names) {
          rendered.add(one);
        }
        if (result.unresolved) {
          unresolved.add(name);
        }
      }
    }
  }
  return { names: rendered, unresolved: [...unresolved] };
};

/** Where a selector stands first, and whether it stands on a class the part renders, outside a `:not()`, which draws nothing for it. */
/** Every selector by attribute and by state, drawn only from a compound whose classes the part renders. */
export { renderedOf };
export type { Rendered };
