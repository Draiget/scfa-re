// What a style sheet lets run again and again: only what the browser draws without laying out or painting the part anew,
// And only over a time that is zero for a player who asked for less motion. Zero times without an end is no animation.
import { generate, parse, walk } from 'css-tree';
import type { CssNode, Declaration } from 'css-tree';
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import type { SourceFile } from '#checks/files/files.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { asRecord } from '#checks/record.ts';

const MAY_CHANGE = new Set(['box-shadow', 'opacity', 'rotate', 'scale', 'transform', 'translate']);

const MOTION = 'motion';
const LESS = 'reduced';

/** The times, as custom properties, that are zero for a player who asked for less motion. */
const stillTimesOf = ({ definitions }: CheckedSource): ReadonlySet<string> =>
  new Set(
    definitions.all
      .filter(
        ({ answer, choice, type, value }) =>
          type === 'duration' && choice === MOTION && answer === LESS && asRecord(value)['value'] === 0,
      )
      .map(({ name }) => `--${name}`),
  );

interface Motion {
  /** The declarations of every keyframe. */
  readonly changes: readonly Declaration[];
  readonly repeats: boolean;
  readonly times: readonly Declaration[];
}

const motionIn = (text: string): Motion => {
  const changes: Declaration[] = [];
  const times: Declaration[] = [];
  let repeats = false;
  walk(parse(text, { positions: true }), function visit(node: CssNode) {
    if (node.type !== 'Declaration') {
      return;
    }
    if (this.atrule?.name === 'keyframes') {
      changes.push(node);
    } else if (node.property === 'animation-duration') {
      times.push(node);
    }
    repeats ||= node.property === 'animation-iteration-count';
  });
  return { changes, repeats, times };
};

const timesIn = ({ value }: Declaration): readonly string[] =>
  generate(value)
    .split(',')
    .map((time) => time.trim().replace(/^var\((?<name>[^)]*)\)$/u, '$<name>'));

/** The folder a sheet stands in: the sheets of a part stand together in its folder. */
const folderOf = (name: string): string => {
  const at = name.lastIndexOf('/');
  return at === -1 ? '' : name.slice(0, at);
};

/**
 * In sheets of a part where something repeats, every keyframe and every time of an animation is judged: which
 * Rule gives an element its keyframes and which its count is known only on the page, so a part is judged whole,
 * Even where its keyframes stand in a sheet without the count.
 */
const checkRepeating = (files: readonly SourceFile[], still: ReadonlySet<string>): readonly Finding[] => {
  const motions = files.map((file) => ({ file, motion: motionIn(file.text) }));
  const repeating = new Set(motions.filter(({ motion }) => motion.repeats).map(({ file }) => folderOf(file.name)));
  return motions.flatMap(({ file: { name }, motion: { changes, times } }) => {
    if (!repeating.has(folderOf(name))) {
      return [];
    }
    const at = (node: CssNode): string => `${name}:${String(node.loc?.start.line ?? 0)}`;
    return [
      ...changes
        .filter(({ property }) => !MAY_CHANGE.has(property))
        .map((node) =>
          finding(
            at(node),
            `${node.property} changes in a sheet where an animation repeats, and is drawn anew in each frame; permitted are ${[...MAY_CHANGE].join(', ')}`,
          ),
        ),
      ...times.flatMap((node) =>
        timesIn(node)
          .filter((time) => !still.has(time))
          .map((time) =>
            finding(
              at(node),
              `${time} is not zero for a player who asked for less motion, in a sheet where an animation repeats; take a beat-* token`,
            ),
          ),
      ),
    ];
  });
};

export { checkRepeating, stillTimesOf };
