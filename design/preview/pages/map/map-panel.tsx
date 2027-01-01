// What opens over a screen, unfolded downwards from the closed node, over the screens below it.
import type { JSX } from 'preact';
import type { ShownScreen } from '#preview/design.ts';
import { MapPanelBody } from './map-panel-body.tsx';
import type { MapWindow } from './map-chip.tsx';

interface MapPanelProperties {
  readonly isOpen: boolean;
  readonly screen: ShownScreen;
  readonly windows: readonly MapWindow[];
}

const MapPanel = ({ isOpen, screen, windows }: MapPanelProperties): JSX.Element => (
  <div class="preview-map-more" inert={!isOpen}>
    <MapPanelBody screen={screen} windows={windows} />
  </div>
);

export { MapPanel };
