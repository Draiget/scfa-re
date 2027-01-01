// The text of the page that the address names.
import type { JSX } from 'preact';
import type { Address } from '#preview/address/address.ts';
import type { Area } from '#preview/areas/areas.ts';
import type { Design } from '#preview/design.ts';
import { SCREENS } from '#preview/list/entries.ts';
import type { Entry } from '#preview/list/entries.ts';
import { stateOf } from '#preview/screen/state/state-of-screen.ts';
import type { Pick } from '#preview/toolbar/pick.ts';
import { AreasPage } from './gathered/areas-page.tsx';
import { GatheredPage } from './gathered/gathered-page.tsx';
import { MapPage } from './map/map-page.tsx';
import type { PageOfDesign } from './page-of.ts';
import { FoundationPage } from './foundation/foundation-page.tsx';
import { PartPage } from './part/part-page.tsx';
import { StubPage } from './screen/stub-page.tsx';
import { ScreensPage } from './screens/screens-page.tsx';

const SCREEN_MAP = 'screen-map';

interface PageBodyProperties {
  readonly address: Address;
  readonly areas: readonly Area[];
  readonly design: Design;
  /** The page in the list; nothing when the address names none. */
  readonly entry: Entry | undefined;
  readonly onPick: Pick;
  readonly page: PageOfDesign;
}

const PageBody = ({
  address: { options, path },
  areas,
  design,
  entry,
  onPick,
  page,
}: PageBodyProperties): JSX.Element => {
  const area = areas.find((one) => one.path === path);
  if (page.kind === 'part') {
    return <PartPage design={design} options={options} part={page.part} />;
  }
  if (page.kind === 'foundation') {
    return <FoundationPage file={page.file} />;
  }
  if (area?.key === SCREENS) {
    return <ScreensPage area={area} design={design} onPick={onPick} options={options} />;
  }
  if (area?.key === SCREEN_MAP) {
    return <MapPage area={area} design={design} options={options} />;
  }
  const screen = page.kind === 'screen' ? page.screen : undefined;
  if (screen !== undefined && stateOf(screen) !== undefined) {
    return <StubPage design={design} screen={screen} />;
  }
  return entry === undefined ? (
    <AreasPage areas={areas} name="There is no such page" open={path} says={`Nothing has the address "${path}".`} />
  ) : (
    <GatheredPage
      design={design}
      entry={entry}
      options={options}
      page={page}
      says={area?.says ?? screen?.says ?? entry.common}
    />
  );
};

export { PageBody };
