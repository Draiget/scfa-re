// ChangeMap: the maps to choose from, over the map of the room. A press on one takes it.
import type { JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/change-map.ts';
import type { ChangeMapProperties } from '#generated/widgets/dialogs/change-map.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { SidePage } from '#parts/components/overlays/side-page/side-page.tsx';
import { MapGrid } from '#parts/components/selection/map-grid/map-grid.tsx';
import type { ShownMap } from '#parts/components/selection/map-grid/map-grid.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { Tools } from './tools.tsx';

interface Around extends Omit<ChangeMapProperties, 'onChoose'> {
  /** The map in use, by its own name for it. */
  readonly chosen: string;
  /** How many filters stand against the maps. */
  readonly filtersActive: number;
  /** The maps that the search and the filters leave, in their order. */
  readonly maps: readonly ShownMap[];
  /** Called with the map that is wanted, by its own name for it. */
  readonly onChoose: (id: string) => void;
  /** The map of the room is free again: whoever placed the page takes it away. */
  readonly onLeft: () => void;
  /** Called with the new words of the search on each keystroke. */
  readonly onSearch: (text: string) => void;
  /** The search as written. */
  readonly search: string;
}

const ChangeMap = ({
  chosen,
  filtersActive,
  leaving = first.leaving,
  maps,
  onChoose,
  onClose,
  onFilters,
  onLeft,
  onRandom,
  onSearch,
  onShowAll,
  search,
  total,
}: Around): JSX.Element => {
  const random = useMemo(
    (): VNode => <Button label={texts['maps/random']} onActivate={onRandom} sign="again" size="small" />,
    [onRandom],
  );
  const tools = useMemo(
    (): VNode => <Tools filtersActive={filtersActive} onFilters={onFilters} onSearch={onSearch} search={search} />,
    [filtersActive, onFilters, onSearch, search],
  );
  return (
    <SidePage
      beside={random}
      leaving={leaving}
      note={filled(texts['maps/shown'], { shown: maps.length, total })}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['maps/title']}
      tools={tools}
    >
      <MapGrid cards="small" chosen={chosen} maps={maps} onChoose={onChoose} onShowAll={onShowAll} />
    </SidePage>
  );
};

export { ChangeMap };
