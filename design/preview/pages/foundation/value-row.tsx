// One value in a row: how it looks, its name, what it is, and what it is for.
import type { JSX } from 'preact';
import type { FoundationValue } from '#preview/design.ts';
import { ValuePicture } from './value-picture.tsx';

const ValueRow = ({ value }: { readonly value: FoundationValue }): JSX.Element => (
  <li class="preview-value">
    <ValuePicture value={value} />
    <b>{value.name}</b>
    <span>{value.text}</span>
    <span>{value.says}</span>
  </li>
);

export { ValueRow };
