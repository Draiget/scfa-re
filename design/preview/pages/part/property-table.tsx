// Everything that a part can be given: what it means, what it can be, and what holds when nobody gives it.
import type { JSX } from 'preact';
import type { Property } from '#preview/design.ts';
import { PageSection } from '#preview/pages/page-section.tsx';

const HEADS = ['Name', 'Meaning', 'Values', 'Unless given'];

const valuesOf = ({ answers, kind }: Property): string => (kind === 'choice' ? answers.join(', ') : kind);

const standardOf = ({ isOptional, standard }: Property): string => {
  if (standard !== '') {
    return standard;
  }
  return isOptional ? 'left out' : 'has to be given';
};

const PropertyTable = ({ properties }: { readonly properties: readonly Property[] }): JSX.Element | undefined => {
  const headLine = (
    <tr>
      {HEADS.map((head) => (
        <th key={head}>{head}</th>
      ))}
    </tr>
  );
  const lines = properties.map((property) => (
    <tr key={property.name}>
      <th scope="row">{property.name}</th>
      <td>{property.says}</td>
      <td class="preview-values">{valuesOf(property)}</td>
      <td>{standardOf(property)}</td>
    </tr>
  ));
  return lines.length === 0 ? undefined : (
    <PageSection head="What it takes">
      <table class="preview-table">
        <thead>{headLine}</thead>
        <tbody>{lines}</tbody>
      </table>
    </PageSection>
  );
};

export { PropertyTable };
