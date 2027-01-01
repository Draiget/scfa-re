// Reads permitted.json: for each property of CSS the tokens, words and functions that it may take.
import permitted from './permitted.json' with { type: 'json' };

/** What the properties of one group may hold. Everything that is not named is refused. */
interface PermittedGroup {
  readonly properties: readonly string[];
  /** The types of tokens. */
  readonly tokens?: readonly string[];
  readonly words?: readonly string[];
  readonly functions?: readonly string[];
  /** The value is a name that the style sheet itself gives, such as that of its keyframes. */
  readonly names?: boolean;
}

interface PermittedCss {
  readonly everywhere: readonly string[];
  readonly media: readonly string[];
  /** The conditions on a feature that not every browser has yet; the sheet must also look right without it. */
  readonly supports: readonly string[];
  readonly atRules: readonly string[];
  readonly keyframes: readonly string[];
  readonly groups: readonly PermittedGroup[];
}

const permittedCss: PermittedCss = permitted;

const groupOf: ReadonlyMap<string, PermittedGroup> = new Map(
  permittedCss.groups.flatMap((group) => group.properties.map((property) => [property, group] as const)),
);

export { groupOf, permittedCss };
export type { PermittedGroup };
