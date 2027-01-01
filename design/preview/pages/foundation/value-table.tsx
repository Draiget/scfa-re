// The values of a file, one row for each.
import './value-table.css';
import type { JSX } from 'preact';
import type { FoundationValue } from '#preview/design.ts';
import { ValueRow } from './value-row.tsx';

const ValueTable = ({ values }: { readonly values: readonly FoundationValue[] }): JSX.Element => (
  <ul>
    {values.map((value) => (
      <ValueRow key={value.id} value={value} />
    ))}
  </ul>
);

export { ValueTable };
