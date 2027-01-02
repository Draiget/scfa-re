// A page as a card: its picture, if there is one, its name and one line what it is for. All of it is the link.
import './cards.css';
import type { JSX, VNode } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import { CardWords } from './card-words.tsx';

interface PageCardProperties {
  /** Its picture, which is only looked at. */
  readonly children?: VNode | undefined;
  /** It is as wide as two others. */
  readonly isWide?: boolean;
  /** What kind of thing it is, where not all around it are the same. */
  readonly kind?: string | undefined;
  readonly name: string;
  readonly path: string;
  readonly says: string;
}

const PageCard = ({ children, isWide = false, kind, name, path, says }: PageCardProperties): JSX.Element => (
  <li class="preview-page-card" data-wide={isWide || undefined}>
    {children === undefined ? undefined : (
      <div aria-hidden="true" class="preview-picture" inert>
        {children}
      </div>
    )}
    <PageLink label={name} path={path}>
      <CardWords kind={kind} name={name} says={says} />
    </PageLink>
  </li>
);

export { PageCard };
