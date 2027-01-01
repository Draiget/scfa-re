// The words of the kinds, the columns and the filters of the list of games, and how a word is known to be one of them.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { FilterId } from '#parts/widgets/bars/filter-panel/filter-choice.ts';
import type { Column, Kind } from './shown-games.ts';

const KINDS = [
  { label: texts['menu-games/kind-all'], value: 'all' },
  { label: texts['menu-games/kind-faf'], value: 'faf' },
  { label: texts['menu-games/kind-client-server'], value: 'client-server' },
] as const;

const SORTS = [
  { label: texts['menu-games/game'], value: 'Title' },
  { label: texts['menu-games/map'], value: 'Map' },
  { label: texts['menu-games/players'], value: 'Players' },
  { label: texts['menu-games/average'], value: 'Rating' },
  { label: texts['menu-games/open-for'], value: 'Age' },
] as const;

const filterWords: Readonly<Record<FilterId, string>> = {
  fits: texts['menu-games/filter-fits'],
  friends: texts['menu-games/filter-friends'],
  have: texts['menu-games/filter-have'],
  open: texts['menu-games/filter-open'],
  plain: texts['menu-games/filter-plain'],
  unlocked: texts['menu-games/filter-unlocked'],
};

const isKind = (value: string): value is Kind => KINDS.some((kind) => kind.value === value);
const isColumn = (value: string): value is Column => SORTS.some((sort) => sort.value === value);
const isFilter = (value: string): value is FilterId => Object.hasOwn(filterWords, value);

const FILTERS: readonly FilterId[] = Object.keys(filterWords).filter((value) => isFilter(value));

export { FILTERS, KINDS, SORTS, filterWords, isColumn, isFilter, isKind };
