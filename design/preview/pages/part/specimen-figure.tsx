// The part with one of its values, and below it the name of the value.
import type { JSX } from 'preact';
import type { Specimen } from '#preview/design.ts';

const SpecimenFigure = ({ specimen: { name, shown } }: { readonly specimen: Specimen }): JSX.Element => (
  <figure class="preview-specimen">
    <div class="preview-specimen-part">{shown}</div>
    {name === '' ? undefined : <figcaption>{name}</figcaption>}
  </figure>
);

export { SpecimenFigure };
