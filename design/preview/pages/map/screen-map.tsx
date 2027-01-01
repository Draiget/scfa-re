// The map of the screens as a whiteboard in the bar of the preview: the whole tree lies on it, centred and fitted,
// And is moved and magnified as one layer, with no scrolling. A press unfolds a screen downwards in its place and
// Shows its windows; the eye in a closed screen opens it; hovering a screen lights the way from the first screen.
import './screen-map.css';
import './screen-map-more.css';
import './screen-map-state.css';
import type { JSX } from 'preact';
import { useCallback, useMemo, useState } from 'preact/hooks';
import type { Design } from '#preview/design.ts';
import { SECTION } from '#preview/list/entries.ts';
import { MapBoardView } from './map-board-view.tsx';
import { NODE_HEIGHT, layoutTree } from './map-layout.ts';
import type { TreeLayout } from './map-layout.ts';
import { MapLegend } from './map-legend.tsx';
import { MapTree } from './map-tree.tsx';
import type { NodeData } from './map-tree.tsx';
import { ALL, mapOf, screenCoverage, sectionCoverage, totalsOf, windowCoverage } from './map-of.ts';
import type { Place } from './map-of.ts';

const HINT = 'A click unfolds a screen and shows its windows. The eye opens it.';

interface ScreenMapProperties {
  readonly design: Design;
  /** The board is moved and magnified; without it the tree only stands fitted, as a small picture. */
  readonly interactive?: boolean | undefined;
  /** The totals and the filter by state above the board, where the map has room for them. */
  readonly withFilter?: boolean | undefined;
}

const flattenOf = (places: readonly Place[]): readonly Place[] =>
  places.flatMap((place) => [place, ...flattenOf(place.leads)]);

/** Each laid-out screen with how far it has come and the windows over it. */
const nodeDataOf = (
  places: readonly Place[],
  layout: TreeLayout,
  partIds: ReadonlySet<string>,
): readonly NodeData[] => {
  const laidById = new Map(layout.nodes.map((node) => [node.place.screen.id, node]));
  return flattenOf(places).flatMap((place) => {
    const laid = laidById.get(place.screen.id);
    if (laid === undefined) {
      return [];
    }
    const coverage =
      place.screen.kind === SECTION
        ? sectionCoverage(place, partIds)
        : screenCoverage(place.screen, place.windows, partIds);
    const windows = place.windows.map((screen) => {
      const window = windowCoverage(screen, partIds);
      return {
        coverage: window,
        screen,
        target: place.screen.isDrawn && window.state === 'Done' ? place.screen.id : screen.id,
      };
    });
    return [{ coverage, node: laid, windows }];
  });
};

const pathOf = (parentById: ReadonlyMap<string, string | undefined>, id: string | undefined): ReadonlySet<string> => {
  const path = new Set<string>();
  let at = id;
  while (at !== undefined && at !== '') {
    path.add(at);
    at = parentById.get(at);
  }
  return path;
};

/** How far down the middle of the first screen stands. */
const startOf = ({ nodes }: ReturnType<typeof layoutTree>): number =>
  (nodes.find(({ parentId }) => parentId === undefined)?.y ?? 0) + NODE_HEIGHT / 2;

const ScreenMap = ({ design, interactive = true, withFilter = false }: ScreenMapProperties): JSX.Element => {
  const places = useMemo(() => mapOf(design.screens), [design.screens]);
  const partIds = useMemo(() => new Set(design.parts.map(({ id }) => id)), [design.parts]);
  const totals = useMemo(() => totalsOf(places, partIds), [places, partIds]);
  const layout = useMemo(() => layoutTree(places), [places]);
  const parentById = useMemo(
    () => new Map(layout.nodes.map((node) => [node.place.screen.id, node.parentId])),
    [layout],
  );
  const nodesData = useMemo(() => nodeDataOf(places, layout, partIds), [layout, partIds, places]);
  const [filter, setFilter] = useState(ALL);
  const [openId, setOpenId] = useState<string>();
  const [selectedId, setSelectedId] = useState<string>();
  const [hoverId, setHoverId] = useState<string>();
  const litId = hoverId !== undefined && hoverId !== '' ? hoverId : selectedId;
  const lit = pathOf(parentById, litId);
  const toggle = useCallback((id: string): void => {
    setSelectedId(id);
    setOpenId((before) => (before === id ? '' : id));
  }, []);
  const hover = useCallback((id?: string): void => {
    setHoverId(id ?? '');
  }, []);
  const pick = useCallback(
    (picked: string): (() => void) =>
      (): void => {
        setFilter(picked);
      },
    [],
  );
  return (
    <section class="preview-map" data-filter={filter}>
      {withFilter ? <MapLegend filter={filter} onPick={pick} totals={totals} /> : undefined}
      {withFilter ? <p class="preview-map-hint">{HINT}</p> : undefined}
      <MapBoardView height={layout.height} interactive={interactive} start={startOf(layout)} width={layout.width}>
        <MapTree
          edges={layout.edges}
          filter={filter}
          lit={lit}
          litId={litId}
          nodes={nodesData}
          onHover={hover}
          onToggle={toggle}
          openId={openId}
        />
      </MapBoardView>
    </section>
  );
};

export { ScreenMap };
