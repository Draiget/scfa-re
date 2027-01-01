// The ways through the preview, in view on every page: a link to each area, and the one that the page lies in is marked.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import type { Area } from './areas.ts';

interface AreaLinksProperties {
  readonly areas: readonly Area[];
  /** The key of the area that the open page lies in. */
  readonly open: string | undefined;
}

const AreaLinks = ({ areas, open }: AreaLinksProperties): JSX.Element => (
  <nav aria-label="Areas" class="preview-areas">
    {areas.map(({ key, name, path }) => (
      <PageLink class="preview-area" isOpen={key === open} key={key} path={path}>
        {name}
      </PageLink>
    ))}
  </nav>
);

export { AreaLinks };
