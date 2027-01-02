// The list by keyboard: up and down go from row to row, Home and End to the first and the last one.
import type { KeyPress } from '#preview/address/page-link.tsx';

const ROW = '[data-row]';
const LIST = 'nav';

/** Where each key leads from the row with this index. */
const KEYS: Readonly<Record<string, (at: number, last: number) => number>> = {
  ArrowDown: (at, last) => Math.min(at + 1, last),
  ArrowUp: (at) => Math.max(at - 1, 0),
  End: (_, last) => last,
  Home: () => 0,
};

/** The press of a key on a row of the list. */
const pressOnRow = (event: KeyPress): void => {
  const { currentTarget: at, key } = event;
  const rows = [...(at.closest(LIST)?.querySelectorAll<HTMLElement>(ROW) ?? [])];
  const next = KEYS[key]?.(
    rows.findIndex((row) => row.isSameNode(at)),
    rows.length - 1,
  );
  if (next !== undefined) {
    event.preventDefault();
    rows[next]?.focus();
  }
};

export { pressOnRow };
