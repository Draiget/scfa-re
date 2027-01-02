// What an element is built of may stand no higher than its level allows: a level is built only of the levels in its
// Built-of list, a component also of components, and no widget holds a widget. The list comes from the code that
// Draws the elements, which is the one place that says what each one is built of.
import type { Finding } from '#checks/finding.ts';
import { finding } from '#checks/finding.ts';
import type { LevelDef } from '#checks/source/groups.ts';
import type { Part } from '#checks/source/parts.ts';

type Placed = Pick<Part, 'level' | 'path'>;
type Built = Pick<LevelDef, 'builtOf' | 'id'>;

interface Asked {
  readonly parts: readonly Placed[];
  readonly levels: readonly Built[];
  readonly builtOf: ReadonlyMap<string, readonly string[]>;
  readonly placeOf: (from: Placed, to: string) => string;
}

const checkBuiltOf = ({ builtOf, levels, parts, placeOf }: Asked): readonly Finding[] =>
  parts.flatMap((part) => {
    const own = levels.find(({ id }) => id === part.level);
    if (own === undefined) {
      return [];
    }
    return (builtOf.get(part.path) ?? []).flatMap((path) => {
      const other = parts.find((one) => one.path === path);
      return other !== undefined && own.builtOf.includes(other.level)
        ? []
        : [
            finding(
              placeOf(part, path),
              `"${path}" stands there; allowed: built only of ${own.builtOf.join(', ') || 'nothing'}`,
            ),
          ];
    });
  });

export { checkBuiltOf };
