// A section of a page under its head, and behind the head a word that says more about it.
import type { JSX, VNode } from 'preact';

interface PageSectionProperties {
  readonly children: readonly (VNode | undefined)[] | VNode;
  readonly head: string;
  readonly more?: string;
}

const PageSection = ({ children, head, more }: PageSectionProperties): JSX.Element => (
  <section class="preview-section">
    <h2>
      {head}
      {more === undefined ? undefined : <small>{more}</small>}
    </h2>
    {children}
  </section>
);

export { PageSection };
