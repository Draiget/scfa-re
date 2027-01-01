// A page that is read down. The bar above it says where it lies, and has the tools of the picture where it shows a part.
import type { ComponentProps, JSX } from 'preact';
import { Trail } from '#preview/areas/trail.tsx';
import type { Entry } from '#preview/list/entries.ts';
import { ListButton } from '#preview/list/list-button.tsx';
import { Toolbar } from '#preview/toolbar/toolbar.tsx';
import { PageBody } from './page-body.tsx';

interface TextPageProperties extends Omit<ComponentProps<typeof PageBody>, 'entry'> {
  readonly trail: readonly Entry[];
}

/** The first page and an area without pages have nothing to say in a bar. */
const isBare = (trail: readonly Entry[]): boolean =>
  trail[0] === undefined || trail[0].path === '' || (trail.length === 1 && trail[0].entries.length === 0);

const TextPage = ({ address, areas, design, onPick, page, trail }: TextPageProperties): JSX.Element => (
  <>
    {isBare(trail) ? undefined : (
      <div class="preview-bar">
        <ListButton />
        <Trail trail={trail} />
        {page.kind === 'part' ? <Toolbar design={design} onPick={onPick} options={address.options} /> : undefined}
      </div>
    )}
    <main class="preview-main">
      <PageBody address={address} areas={areas} design={design} entry={trail.at(-1)} onPick={onPick} page={page} />
    </main>
  </>
);

export { TextPage };
