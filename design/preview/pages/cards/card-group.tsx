// Cards that belong together, under a head that says what they are and one line why.
import './cards.css';
import type { JSX, VNode } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import { NothingYet } from '#preview/pages/gathered/nothing-yet.tsx';

interface CardGroupProperties {
  readonly children: readonly VNode[];
  readonly name: string;
  /** What gathers them can have a page of its own. */
  readonly path?: string | undefined;
  readonly says?: string | undefined;
}

const CardGroup = ({ children, name, path, says }: CardGroupProperties): JSX.Element => {
  const head = path === undefined ? name : <PageLink path={path}>{name}</PageLink>;
  return (
    <section class="preview-group">
      <header>
        <h2>{head}</h2>
        {says === undefined || says === '' ? undefined : <p>{says}</p>}
      </header>
      {children.length === 0 ? <NothingYet /> : <ul class="preview-cards">{children}</ul>}
    </section>
  );
};

export { CardGroup };
