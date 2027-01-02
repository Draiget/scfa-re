// The head of a screen on the map: pressing it unfolds the screen downwards in its place.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { ShownScreen } from '#preview/design.ts';
import { MapMark } from './map-mark.tsx';
import { MapWords } from './map-words.tsx';
import type { Coverage } from './map-of.ts';

interface MapHeadProperties {
  readonly coverage: Coverage;
  readonly isOpen: boolean;
  readonly onHover: (id?: string) => void;
  readonly onToggle: (id: string) => void;
  readonly screen: ShownScreen;
  readonly windowsCount: number;
}

const MapHead = ({ coverage, isOpen, onHover, onToggle, screen, windowsCount }: MapHeadProperties): JSX.Element => {
  const { id, name, openedBy } = screen;
  const shortLine =
    windowsCount === 0 ? openedBy || 'start' : `${windowsCount} ${windowsCount === 1 ? 'window' : 'windows'}`;
  const handlePress = useCallback((): void => {
    onToggle(id);
  }, [id, onToggle]);
  const handleShow = useCallback((): void => {
    onHover(id);
  }, [id, onHover]);
  return (
    <button aria-expanded={isOpen} class="preview-map-head" onClick={handlePress} onFocus={handleShow} type="button">
      <MapWords name={name} shortLine={shortLine} />
      <MapMark coverage={coverage} text={coverage.state === 'Not yet' ? 'to do' : coverage.label} />
    </button>
  );
};

export { MapHead };
