// Links to other pages on one line, behind the word that says what they are. Without a link there is no line.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import type { NamedLink } from './links-to.ts';
import { WordRow } from './word-row.tsx';

interface LinkRowProperties {
  readonly head: string;
  readonly links: readonly NamedLink[];
}

const LinkRow = ({ head, links }: LinkRowProperties): JSX.Element | undefined => {
  const lines = links.map(({ name, path }) => (
    <li key={path}>
      <PageLink path={path}>{name}</PageLink>
    </li>
  ));
  return lines.length === 0 ? undefined : (
    <WordRow head={head}>
      <ul>{lines}</ul>
    </WordRow>
  );
};

export { LinkRow };
