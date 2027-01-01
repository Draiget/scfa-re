// The page of one file of the foundations: what it is for, and its values.
import type { JSX } from 'preact';
import type { FoundationMember } from '#preview/design.ts';
import { PageHead } from '#preview/pages/page-head.tsx';
import { PageSection } from '#preview/pages/page-section.tsx';
import { ValueTable } from './value-table.tsx';

const FoundationPage = ({ file: { name, says, shown, values } }: { readonly file: FoundationMember }): JSX.Element => (
  <>
    <PageHead name={name} says={says} />
    {shown}
    <PageSection head="Values">
      <ValueTable values={values} />
    </PageSection>
  </>
);

export { FoundationPage };
