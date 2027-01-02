// HostMap: the picture of the map beside the form, with its name and size and the change of it.
import type { JSX, VNode } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { HostMapWords } from './host-map-words.tsx';
import styles from './host-window.module.css';

interface Around {
  /** The picture of the map. Without it its place stands empty. */
  readonly map?: VNode | undefined;
  /** The side of the map, in kilometres. */
  readonly mapKm: number;
  /** The name of the map. */
  readonly mapName: string;
  /** How many places the map has. */
  readonly mapPlaces: number;
  /** Called when the change of the map is pressed, so whoever placed the window changes it. */
  readonly onMap: () => void;
}

const HostMap = ({ map, mapKm, mapName, mapPlaces, onMap }: Around): JSX.Element => {
  const mapLine = filled(texts['menu-games/map-size'], { km: mapKm, places: mapPlaces });
  return (
    <aside class={styles['map']}>
      {map}
      <div class={styles['map-row']}>
        <HostMapWords mapLine={mapLine} mapName={mapName} />
        <Button label={texts['menu-games/change-map']} onActivate={onMap} sign="map" />
      </div>
    </aside>
  );
};

export { HostMap };
