// The ways to the areas that the first page shows no picture of.
import type { JSX } from 'preact';
import type { Area } from '#preview/areas/areas.ts';
import { PageCard } from '#preview/pages/cards/page-card.tsx';

const StartWays = ({ areas }: { readonly areas: readonly Area[] }): JSX.Element => (
  <ul class="preview-start-ways">
    {areas.map(({ key, name, path, says }) => (
      <PageCard key={key} name={name} path={path} says={says} />
    ))}
  </ul>
);

export { StartWays };
