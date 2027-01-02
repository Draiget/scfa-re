// One screen on the map: a small node of one height in its place on the board. Pressing its head unfolds its
// Windows downwards in its place; the eye in the closed node opens the screen itself.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { ShownScreen } from '#preview/design.ts';
import { NODE_HEIGHT, NODE_WIDTH } from './map-layout.ts';
import { MapEye } from './map-eye.tsx';
import { MapHead } from './map-head.tsx';
import { MapPanel } from './map-panel.tsx';
import type { MapWindow } from './map-chip.tsx';
import type { Coverage } from './map-of.ts';

interface MapNodeProperties {
  readonly coverage: Coverage;
  readonly isDimmed: boolean;
  readonly isNow: boolean;
  readonly isOpen: boolean;
  readonly isWay: boolean;
  readonly onHover: (id?: string) => void;
  readonly onToggle: (id: string) => void;
  readonly screen: ShownScreen;
  readonly windows: readonly MapWindow[];
  readonly x: number;
  readonly y: number;
}

const MapNode = ({
  coverage,
  isDimmed,
  isNow,
  isOpen,
  isWay,
  onHover,
  onToggle,
  screen,
  windows,
  x,
  y,
}: MapNodeProperties): JSX.Element => {
  const { id, kind } = screen;
  const handleShow = useCallback((): void => {
    onHover(id);
  }, [id, onHover]);
  const handleHide = useCallback((): void => {
    onHover();
  }, [onHover]);
  const look = [
    'preview-map-node',
    isOpen ? 'is-open' : '',
    isNow ? 'is-now' : '',
    isWay ? 'is-way' : '',
    isDimmed ? 'is-dimmed' : '',
  ]
    .filter((one) => one !== '')
    .join(' ');
  return (
    <foreignObject class="preview-map-box" height={NODE_HEIGHT} width={NODE_WIDTH} x={x} y={y}>
      <div
        class={look}
        data-kind={kind}
        data-state={coverage.state}
        onMouseEnter={handleShow}
        onMouseLeave={handleHide}
      >
        <MapHead
          coverage={coverage}
          isOpen={isOpen}
          onHover={onHover}
          onToggle={onToggle}
          screen={screen}
          windowsCount={windows.length}
        />
        <MapEye screenId={id} />
        <MapPanel isOpen={isOpen} screen={screen} windows={windows} />
      </div>
    </foreignObject>
  );
};

export { MapNode };
