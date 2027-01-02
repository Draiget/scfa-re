// Pages of the list that have something in common, under the heading that says it.
import type { JSX } from 'preact';
import type { Block } from './blocks.ts';
import { ListRow } from './list-row.tsx';

interface ListBlockProperties {
  readonly block: Block;
  /** The path of the open page, or of the page that the open window lies over. */
  readonly marked: string | undefined;
}

const ListBlock = ({ block: { head, isWithin, rows }, marked }: ListBlockProperties): JSX.Element => (
  <section data-within={isWithin || undefined}>
    {head === undefined ? undefined : <h2>{head}</h2>}
    <ul>
      {rows.map((row) => (
        <ListRow isOpen={row.path === marked} key={row.key} row={row} />
      ))}
    </ul>
  </section>
);

export { ListBlock };
