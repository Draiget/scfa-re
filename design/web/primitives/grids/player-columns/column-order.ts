// The columns of the list of players, in the order in which they stand.
const COLUMN_ORDER = ['place', 'faction', 'rating', 'name', 'ready', 'ping', 'speed', 'team', 'remove'] as const;

type Column = (typeof COLUMN_ORDER)[number];

export { COLUMN_ORDER };
export type { Column };
