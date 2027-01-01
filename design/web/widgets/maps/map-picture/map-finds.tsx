// MapFinds: the signs of all deposits on a map.
import type { JSX } from 'preact';
import { MapFind } from './map-find.tsx';
import type { Find } from '#parts/components/data-display/map-sketch/map-sketch.tsx';

interface FindsProperties {
  readonly finds: readonly Find[];
}

const MapFinds = ({ finds }: FindsProperties): JSX.Element => (
  <>
    {finds.map(({ kind, x, y }) => (
      <MapFind key={`${kind}-${String(x)}-${String(y)}`} kind={kind} x={x} y={y} />
    ))}
  </>
);

export { MapFinds };
