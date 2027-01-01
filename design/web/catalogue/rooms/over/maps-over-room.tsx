// The choice of maps over the map of the room, and the panel of its filters beside their button.
// What is chosen is the map of the room, and its places follow it.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { nameOfAll } from '#catalogue/opened.ts';
import type { Opening } from '#catalogue/opened.ts';
import { OverScreen } from '#catalogue/over/over-screen.tsx';
import type { RosterAction } from '#catalogue/rooms/roster-seats.ts';
import { ChangeMap } from '#parts/widgets/dialogs/change-map/change-map.tsx';
import { MapFilters } from '#parts/widgets/dialogs/map-filters/map-filters.tsx';
import { MapsPage } from '#parts/widgets/dialogs/maps-page/maps-page.tsx';
import type { Form } from '#catalogue/rooms/form-of-screen.ts';
import { SHOWN_MAPS, mapOf } from './shown-maps.ts';
import { useMapFilter } from './use-map-filter.ts';

interface Given extends Opening {
  readonly act: (action: RosterAction) => void;
  /** The map in use. */
  readonly chosen: string;
  readonly form: Form;
  readonly leaving: boolean;
  readonly onClose: () => void;
  readonly onLeft: () => void;
  readonly onMap: (id: string) => void;
}

const MAPS = 'maps';
/** The panel of the filters lies over the page of the maps. */
const FILTERS = nameOfAll([MAPS, 'filters']);

const MapsOverRoom = ({ act, chosen, form, leaving, onClose, onLeft, onMap, onOpened, opened }: Given): JSX.Element => {
  const { active, filters, maps, onSearch, onShowAll, search } = useMapFilter();
  const onFilters = useCallback((): void => {
    onOpened(FILTERS);
  }, [onOpened]);
  const endFilters = useCallback((): void => {
    onOpened(MAPS);
  }, [onOpened]);
  const choose = useCallback(
    (id: string): void => {
      onMap(id);
      act({ kind: 'map', places: mapOf(id).places.length });
      onClose();
    },
    [act, onClose, onMap],
  );
  const random = useCallback((): void => {
    const others = maps.filter(({ id }) => id !== chosen);
    const drawn = others[Math.floor(Math.random() * others.length)];
    if (drawn === undefined) {
      act({ kind: 'say', text: 'No other map fits' });
      return;
    }
    choose(drawn.id);
    act({ kind: 'say', text: `${drawn.name} was drawn` });
  }, [act, choose, chosen, maps]);
  const showChosen = useCallback((): void => {
    act({ kind: 'say', text: 'The page of the chosen maps opens in the browser' });
  }, [act]);
  if (form === 'flat' || form === 'tall') {
    return h(MapsPage, {
      ...filters,
      chosen,
      form,
      leaving,
      maps,
      onChoose: choose,
      onChosen: showChosen,
      onClose,
      onLeft,
      onRandom: random,
      onSearch,
      onShowAll,
      search,
      total: SHOWN_MAPS.length,
    });
  }
  const panel: JSX.Element = h(MapFilters, { ...filters, onChosen: showChosen, onClose: endFilters });
  return (
    <>
      <ChangeMap
        chosen={chosen}
        filtersActive={active}
        leaving={leaving}
        maps={maps}
        onChoose={choose}
        onClose={onClose}
        onFilters={onFilters}
        onLeft={onLeft}
        onRandom={random}
        onSearch={onSearch}
        onShowAll={onShowAll}
        search={search}
        total={SHOWN_MAPS.length}
      />
      {opened === FILTERS && (
        <OverScreen from="pressed" onClose={endFilters}>
          {panel}
        </OverScreen>
      )}
    </>
  );
};

export { MapsOverRoom };
