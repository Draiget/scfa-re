// What the search has found, below its field: each page with the area that it lies in.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import { pressOnRow } from '#preview/list/keys.ts';
import type { Found } from './found.ts';

interface FoundPagesProperties {
  readonly found: readonly Found[];
  readonly open: string;
}

const NO_PAGE = 'No page has these words in its name.';

const FoundPages = ({ found, open }: FoundPagesProperties): JSX.Element => {
  const lines = found.map(({ area, key, name, path }) => (
    <li key={key}>
      <PageLink class="preview-found-page" isOpen={path === open} onKeyDown={pressOnRow} path={path}>
        {name}
      </PageLink>
      <small>{area}</small>
    </li>
  ));
  return (
    <nav aria-label="Found pages" class="preview-found" tabIndex={-1}>
      {lines.length === 0 ? <p>{NO_PAGE}</p> : <ul>{lines}</ul>}
    </nav>
  );
};

export { FoundPages };
