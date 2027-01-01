// A link to the page before or after the open one. Without such a page there is no link.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import type { Entry } from '#preview/list/entries.ts';

interface NeighbourLinkProperties {
  readonly isAfter?: boolean;
  readonly page: Entry | undefined;
}

const NeighbourLink = ({ isAfter = false, page }: NeighbourLinkProperties): JSX.Element | undefined => {
  if (page?.path === undefined) {
    return undefined;
  }
  const { name, path } = page;
  return (
    <PageLink label={`${isAfter ? 'Next' : 'Previous'}: ${name}`} path={path}>
      {isAfter ? `${name} ›` : `‹ ${name}`}
    </PageLink>
  );
};

export { NeighbourLink };
