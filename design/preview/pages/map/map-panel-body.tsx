// What an unfolded screen shows: what it is for, and its windows and states.
import type { JSX } from 'preact';
import type { ShownScreen } from '#preview/design.ts';
import { MapChip } from './map-chip.tsx';
import type { MapWindow } from './map-chip.tsx';

interface MapPanelBodyProperties {
  readonly screen: ShownScreen;
  readonly windows: readonly MapWindow[];
}

const WINDOWS = 'Its windows and states';

const MapPanelBody = ({ screen, windows }: MapPanelBodyProperties): JSX.Element => (
  <div class="preview-map-more-inner">
    {screen.says === '' ? undefined : <p>{screen.says}</p>}
    {windows.length === 0 ? undefined : <h4>{WINDOWS}</h4>}
    {windows.length === 0 ? undefined : (
      <div class="preview-map-chips">
        {windows.map((one) => (
          <MapChip key={one.screen.id} window={one} />
        ))}
      </div>
    )}
  </div>
);

export { MapPanelBody };
