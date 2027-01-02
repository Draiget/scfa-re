// The head of a page: its name, and in a sentence what it is for.
import type { JSX } from 'preact';

interface PageHeadProperties {
  readonly name: string;
  readonly says?: string | undefined;
  readonly where?: string;
}

const PageHead = ({ name, says, where }: PageHeadProperties): JSX.Element => (
  <header class="preview-head">
    <h1 tabIndex={-1}>{name}</h1>
    {says === undefined ? undefined : <p class="preview-lead">{says}</p>}
    {where === undefined ? undefined : <p>{where}</p>}
  </header>
);

export { PageHead };
