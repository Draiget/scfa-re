// What the players of the preview chose and named: what the words of the controls of the room depend on.
import type { ComponentProps } from 'preact';
import type { RuleRow } from '#parts/components/data-display/rule-row/rule-row.tsx';
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import type { RuleOption } from '#parts/widgets/dialogs/rules/rules.tsx';
import type { Row } from '#parts/widgets/lists/player-list/player-list.tsx';
import { wordsOf } from '#catalogue/values-of.ts';
import { OPTIONS } from './windows/rules-data.ts';

interface Said {
  /** The preset was changed since it was chosen. */
  readonly changed: boolean;
  /** The name of the map, where it is not the one of the map that is shown. */
  readonly map: string | undefined;
  /** How many look on. Without it: as many as the preview has. */
  readonly observers: number | undefined;
  readonly options: Pick<ComponentProps<typeof RuleRow>, 'changed' | 'more' | 'value'>;
  /** What is other than usual for every player. */
  readonly player: Partial<Row>;
  /** Without it no preset is in use. */
  readonly preset: string | undefined;
  readonly spawn: string;
  readonly title: string;
}

/** What the row of the options says of them: how many were changed, and how the game is won. */
const saidOfOptions = (options: readonly RuleOption[]): Said['options'] => {
  const count = options.filter(({ standard, value }) => value !== standard).length;
  const victory = options.find(({ key }) => key === 'Victory');
  const won = victory?.values[victory.value] ?? '';
  return count === 0
    ? { changed: false, value: won }
    : { changed: true, more: won, value: filled(texts['rules/changed'], { count }) };
};

const USUAL: Said = {
  changed: false,
  map: undefined,
  observers: undefined,
  options: saidOfOptions(OPTIONS),
  player: {},
  preset: texts['presets/sample'],
  spawn: texts['spawns/fixed'],
  title: texts['room/name'],
};

/** The game option that says where the players begin. */
const SPAWN = 'TeamSpawn';

/** Its values in the short words that the button under the map has room for, in the order of the option. */
const SPAWNS = wordsOf('components/data-display/map-info', 'spawn');

const spawnOf = (options: readonly RuleOption[]): string =>
  SPAWNS[options.find(({ key }) => key === SPAWN)?.value ?? 0] ?? USUAL.spawn;

export { SPAWN, USUAL, saidOfOptions, spawnOf };
export type { Said };
