// The page of the map: a whiteboard that fills all below the bar of the preview, with no scrolling.
import type { JSX } from 'preact';
import type { Area } from '#preview/areas/areas.ts';
import type { Design } from '#preview/design.ts';
import { PageHead } from '#preview/pages/page-head.tsx';
import { ScreenMap } from './screen-map.tsx';

interface MapPageProperties {
  readonly area: Area;
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
}

const MapPage = ({ area: { name, says }, design }: MapPageProperties): JSX.Element => (
  <div class="preview-groups preview-map-page">
    <PageHead name={name} says={says} />
    <ScreenMap design={design} withFilter />
  </div>
);

export { MapPage };
