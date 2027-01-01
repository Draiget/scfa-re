// MapTile: one map of the grid. Its drawing is put together once, however often the maps are narrowed.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { MapCard } from '#parts/components/data-display/map-card/map-card.tsx';
import { MapSketch } from '#parts/components/data-display/map-sketch/map-sketch.tsx';
import type { ShownMap } from './map-choice.ts';

interface Around {
  readonly chosen: boolean;
  readonly map: ShownMap;
  readonly onChoose: (id: string) => void;
}

const MapTile = ({ chosen, map, onChoose }: Around): JSX.Element => {
  const { finds, id, name, picture, size, starts } = map;
  const sketch = useMemo(() => <MapSketch finds={finds} picture={picture} starts={starts} />, [finds, picture, starts]);
  const choose = useCallback((): void => {
    onChoose(id);
  }, [id, onChoose]);
  return <MapCard chosen={chosen} name={name} onChoose={choose} picture={sketch} places={starts.length} size={size} />;
};

export { MapTile };
