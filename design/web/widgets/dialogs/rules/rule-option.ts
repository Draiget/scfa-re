// RuleOption: one option of the game, as whoever places the page knows it, and which of them are shown.
import { texts } from '#generated/foundations/values.ts';

interface RuleOption {
  /** The group of the option: game, teams or ai. */
  readonly group: string;
  /** What the option does, in a few words or sentences. */
  readonly help: string;
  /** The name of the option in the lobby of the game, by which it is told apart. */
  readonly key: string;
  /** The name of the option. */
  readonly name: string;
  /** The value that stands by default, as an index into its values. */
  readonly standard: number;
  /** The value that stands now, as an index into its values. */
  readonly value: number;
  /** The values the option can take, in their order. */
  readonly values: readonly string[];
}

const ONLY_CHANGED = 'changed';

/** What the list can be narrowed to: a group, or what was changed in all of them. */
const NARROWED = [
  { label: texts['rules/group-game'], value: 'game' },
  { label: texts['rules/group-teams'], value: 'teams' },
  { label: texts['rules/group-ai'], value: 'ai' },
  { label: texts['rules/only-changed'], value: ONLY_CHANGED },
] as const;

const isChanged = ({ standard, value }: RuleOption): boolean => value !== standard;

/** What the list is narrowed down to. */
interface Narrowed {
  readonly group: string;
  readonly only: boolean;
  readonly search: string;
}

/** A search and the changed ones go through every group: who looks for an option does not know where it stands. */
const shownOf = (options: readonly RuleOption[], { group, only, search }: Narrowed): readonly RuleOption[] => {
  const find = search.trim().toLowerCase();
  const isMeant = ({ group: own, help, name }: RuleOption): boolean =>
    find === '' ? only || own === group : `${name} ${help}`.toLowerCase().includes(find);
  return options.filter((option) => isMeant(option) && (!only || isChanged(option)));
};

export { NARROWED, ONLY_CHANGED, isChanged, shownOf };
export type { RuleOption };
