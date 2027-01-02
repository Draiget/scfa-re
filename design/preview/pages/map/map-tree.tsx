// The tree itself: the lines between the screens and the screens, the open screen last so that what it unfolds
// Lies over the screens below it. A screen outside the picked state stands dimmed in its place.
import type { JSX } from 'preact';
import { edgePath } from './map-layout.ts';
import type { LaidEdge, LaidNode } from './map-layout.ts';
import { ALL } from './map-of.ts';
import { MapNode } from './map-node.tsx';
import type { MapWindow } from './map-chip.tsx';
import type { Coverage } from './map-of.ts';

interface NodeData {
  readonly coverage: Coverage;
  readonly node: LaidNode;
  readonly windows: readonly MapWindow[];
}

interface MapTreeProperties {
  readonly edges: readonly LaidEdge[];
  readonly filter: string;
  readonly lit: ReadonlySet<string>;
  readonly litId: string | undefined;
  readonly nodes: readonly NodeData[];
  readonly onHover: (id?: string) => void;
  readonly onToggle: (id: string) => void;
  readonly openId: string | undefined;
}

const MapTree = ({ edges, filter, lit, litId, nodes, onHover, onToggle, openId }: MapTreeProperties): JSX.Element => {
  const ordered =
    openId === undefined || openId === ''
      ? nodes
      : [
          ...nodes.filter((data) => data.node.place.screen.id !== openId),
          ...nodes.filter((data) => data.node.place.screen.id === openId),
        ];
  return (
    <g>
      {edges.map((edge) => (
        <path
          aria-hidden="true"
          class={lit.has(edge.to) ? 'preview-map-edge is-lit' : 'preview-map-edge'}
          d={edgePath(edge)}
          key={edge.to}
        />
      ))}
      {ordered.map(({ coverage, node, windows }) => {
        const screenId = node.place.screen.id;
        return (
          <MapNode
            coverage={coverage}
            isDimmed={filter !== ALL && coverage.state !== filter}
            isNow={screenId === litId}
            isOpen={screenId === openId}
            isWay={lit.has(screenId) && screenId !== litId}
            key={screenId}
            onHover={onHover}
            onToggle={onToggle}
            screen={node.place.screen}
            windows={windows}
            x={node.x}
            y={node.y}
          />
        );
      })}
    </g>
  );
};

export { MapTree };
export type { NodeData };
