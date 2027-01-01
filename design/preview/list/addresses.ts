// The address of every page that a design has, for whoever builds a file for each.
import { areasOf, pagesIn } from '#preview/areas/areas.ts';
import { entriesOf } from './entries.ts';
import type { Pages } from './entries.ts';

/** Each once; the start has the empty one. */
const addressesOf = (design: Pages): readonly string[] => {
  const areas = areasOf(entriesOf(design));
  return [...new Set(pagesIn(areas).flatMap(({ path }) => path ?? []))];
};

export { addressesOf };
