// Filters: which filters of the list of games there are, and the kinds beside them.
type FilterId = 'open' | 'fits' | 'unlocked' | 'friends' | 'have' | 'plain';

/** One filter, and whether it is in force. */
interface FilterChoice {
  readonly id: FilterId;
  readonly on: boolean;
}

type KindId = 'all' | 'faf' | 'client-server';

/** One kind of games. Its words stand in the panel. */
interface KindChoice {
  readonly value: KindId;
}

export type { FilterChoice, FilterId, KindChoice, KindId };
