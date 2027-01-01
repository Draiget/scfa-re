// One window over a screen, in the field that the screen unfolds downwards; visually apart from the screens.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import type { ShownScreen } from '#preview/design.ts';
import { SCREENS } from '#preview/list/entries.ts';
import { MapMark } from './map-mark.tsx';
import type { Coverage } from './map-of.ts';

interface MapWindow {
  readonly coverage: Coverage;
  readonly screen: ShownScreen;
  /** The screen that a press opens. */
  readonly target: string;
}

const MapChip = ({ window }: { readonly window: MapWindow }): JSX.Element => (
  <PageLink
    class={`preview-map-chip${window.coverage.state === 'Not yet' ? ' is-not-ready' : ''}`}
    path={`${SCREENS}/${window.target}`}
  >
    <span>{window.screen.name}</span>
    <MapMark coverage={window.coverage} text={window.coverage.state === 'Not yet' ? 'to do' : window.coverage.label} />
  </PageLink>
);

export { MapChip };
export type { MapWindow };
