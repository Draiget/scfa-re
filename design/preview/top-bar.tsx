// The bar at the top, the same on every page and never covered: the start, the areas from what the player sees to what it is made of, and
// The search.
import type { JSX } from 'preact';
import { PageLink } from './address/page-link.tsx';
import { AreaLinks } from './areas/area-links.tsx';
import type { Area } from './areas/areas.ts';
import { Search } from './search/search.tsx';

interface TopBarProperties {
  readonly areas: readonly Area[];
  /** The path of the page that is shown. */
  readonly open: string;
  /** The key of its area. */
  readonly openArea: string | undefined;
  readonly title: string;
}

const TopBar = ({ areas, open, openArea, title }: TopBarProperties): JSX.Element => (
  <header class="preview-top">
    <PageLink class="preview-title" isOpen={open === ''} path="">
      {title}
    </PageLink>
    <AreaLinks areas={areas} open={openArea} />
    <Search areas={areas} open={open} />
  </header>
);

export { TopBar };
