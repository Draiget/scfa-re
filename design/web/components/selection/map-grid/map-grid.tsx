// MapGrid: the maps to choose from, or the way back to all of them.
import type { JSX } from 'preact';
import { first } from '#generated/components/selection/map-grid.ts';
import type { MapGridProperties } from '#generated/components/selection/map-grid.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import type { ShownMap } from './map-choice.ts';
import { MapTile } from './map-tile.tsx';
import styles from './map-grid.module.css';

interface Around extends Omit<MapGridProperties, 'onChoose'> {
  /** The map in use, by its own name for it. */
  readonly chosen: string;
  /** The maps that are left, in their order. */
  readonly maps: readonly ShownMap[];
  /** Called with the map that is wanted, by its own name for it. */
  readonly onChoose: (id: string) => void;
}

const MapGrid = ({ cards = first.cards, chosen, maps, onChoose, onShowAll }: Around): JSX.Element =>
  maps.length === 0 ? (
    <div class={styles['empty']}>
      <span>{texts['maps/no-map-fits']}</span>
      <Button label={texts['maps/show-all']} onActivate={onShowAll} />
    </div>
  ) : (
    <div class={styles['frame']} data-cards={cards}>
      {maps.map((map) => (
        <MapTile chosen={map.id === chosen} key={map.id} map={map} onChoose={onChoose} whole={cards === 'low'} />
      ))}
    </div>
  );

export { MapGrid };
export type { ShownMap } from './map-choice.ts';
