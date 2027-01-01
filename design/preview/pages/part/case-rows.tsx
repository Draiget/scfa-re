// Every case of a part under the words that name it, all on the same lines.
import type { JSX } from 'preact';
import type { Design, PartCase, ShownPart } from '#preview/design.ts';
import { PageSection } from '#preview/pages/page-section.tsx';
import { CaseRow } from './case-row.tsx';

interface CaseRowsProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly part: ShownPart;
}

const CaseRows = ({
  design: { casesOf, ground, sizes },
  options,
  part: { id, layout },
}: CaseRowsProperties): JSX.Element => {
  const groups = [...Map.groupBy(casesOf(id), ({ group }: PartCase) => group)];
  return (
    <>
      {groups.map(([group, cases]) => (
        <PageSection head={group} key={group}>
          {cases.map((one) => (
            <CaseRow ground={ground} key={one.id} layout={layout} one={one} options={options} sizes={sizes} />
          ))}
        </PageSection>
      ))}
    </>
  );
};

export { CaseRows };
