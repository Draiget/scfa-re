// The areas of the tool as cards, each with what is found there: on the first page, and where an address names no page.
import type { JSX } from 'preact';
import type { Area } from '#preview/areas/areas.ts';
import { PageCard } from '#preview/pages/cards/page-card.tsx';
import { PageHead } from '#preview/pages/page-head.tsx';

interface AreasPageProperties {
  readonly areas: readonly Area[];
  readonly name: string;
  /** The path of the page that is open. */
  readonly open: string;
  readonly says: string;
}

const AreasPage = ({ areas, name, open, says }: AreasPageProperties): JSX.Element => (
  <div class="preview-groups">
    <PageHead name={name} says={says} />
    <ul class="preview-cards">
      {areas
        .filter(({ path }) => path !== open)
        .map((area) => (
          <PageCard key={area.key} name={area.name} path={area.path} says={area.says} />
        ))}
    </ul>
  </div>
);

export { AreasPage };
