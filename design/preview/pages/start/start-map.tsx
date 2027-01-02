// The map of the screens on the first page: the same tree as on the map page, small and still, and how far the screens are.
import type { JSX } from 'preact';
import type { Area } from '#preview/areas/areas.ts';
import type { Design } from '#preview/design.ts';
import { PageCard } from '#preview/pages/cards/page-card.tsx';
import { ScreenMap } from '#preview/pages/map/screen-map.tsx';
import { mapOf, totalsOf } from '#preview/pages/map/map-of.ts';

interface StartMapProperties {
  readonly area: Area;
  readonly design: Design;
}

const StartMap = ({ area: { name, path, says }, design }: StartMapProperties): JSX.Element => {
  const partIds = new Set(design.parts.map(({ id }) => id));
  const { screens } = totalsOf(mapOf(design.screens), partIds);
  const kind = `${screens.Done} done, ${screens.Partly} partly, ${screens['Not yet']} not yet`;
  return (
    <PageCard kind={kind} name={name} path={path} says={says}>
      <div class="preview-start-map">
        <ScreenMap design={design} interactive={false} />
      </div>
    </PageCard>
  );
};

export { StartMap };
