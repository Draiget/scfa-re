// The areas of a design, and the way through them to the page that is shown.
import { useMemo } from 'preact/hooks';
import type { Design } from '#preview/design.ts';
import { entriesOf } from '#preview/list/entries.ts';
import type { Entry } from '#preview/list/entries.ts';
import { areasOf, trailTo } from './areas.ts';
import type { Area } from './areas.ts';

interface Areas {
  readonly areas: readonly Area[];
  readonly trail: readonly Entry[];
}

const useAreas = (design: Design, path: string): Areas => {
  const areas = useMemo(() => areasOf(entriesOf(design)), [design]);
  const trail = useMemo(() => trailTo(areas, path), [areas, path]);
  return { areas, trail };
};

export { useAreas };
