// The pages before and after the open one, in the order of the list.
import type { JSX } from 'preact';
import type { Entry } from '#preview/list/entries.ts';
import { neighboursOf } from './areas.ts';
import { NeighbourLink } from './neighbour-link.tsx';

interface NeighboursProperties {
  /** From the area down to the page. */
  readonly trail: readonly Entry[];
}

const Neighbours = ({ trail }: NeighboursProperties): JSX.Element => {
  const { after, before } = neighboursOf(trail);
  return (
    <nav aria-label="Pages beside this one" class="preview-neighbours">
      <NeighbourLink page={before} />
      <NeighbourLink isAfter page={after} />
    </nav>
  );
};

export { Neighbours };
