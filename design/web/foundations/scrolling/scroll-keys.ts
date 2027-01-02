// The arrow keys and the page keys scroll a box, whatever of the part around it has the focus: not every browser lets the
// Keys reach the box itself.

/** What a browser goes on by for an arrow key. */
const LINE = 40;
/** So much of what was seen is seen again, and the reader finds his line. */
const KEPT = 0.125;

const pageOf = ({ clientHeight }: HTMLElement): number => clientHeight * (1 - KEPT);

/** How far each key goes, down and up. */
const DISTANCES: ReadonlyMap<string, (place: HTMLElement) => number> = new Map([
  ['ArrowDown', (): number => LINE],
  ['ArrowUp', (): number => -LINE],
  ['PageDown', pageOf],
  ['PageUp', (place: HTMLElement): number => -pageOf(place)],
]);

/** Whether the key was one that scrolls. */
const scrollByKey = (place: HTMLElement, key: string): boolean => {
  const distance = DISTANCES.get(key);
  if (distance === undefined) {
    return false;
  }
  place.scrollTop += distance(place);
  return true;
};

export { scrollByKey };
