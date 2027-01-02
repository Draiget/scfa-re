// The page of a part: what it is for, the part to try out, all its cases, and then what it takes, says and keeps to.
import './part-page.css';
import type { JSX } from 'preact';
import type { Design, ShownPart } from '#preview/design.ts';
import { Meanings } from '#preview/pages/meanings.tsx';
import { PageHead } from '#preview/pages/page-head.tsx';
import { CaseRows } from './case-rows.tsx';
import { LivePart } from './live-part.tsx';
import { PartLinks } from './part-links.tsx';
import { PropertyTable } from './property-table.tsx';

interface PartPageProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly part: ShownPart;
}

const PartPage = ({ design, options, part }: PartPageProperties): JSX.Element => {
  const { events, id, name, properties, rules, says, where } = part;
  return (
    <>
      <PageHead name={name} says={says} where={where} />
      <LivePart design={design} key={id} options={options} part={part} />
      <CaseRows design={design} options={options} part={part} />
      <PropertyTable properties={properties} />
      <Meanings all={events} head="What it tells" />
      <Meanings all={rules} head="What always holds" />
      <PartLinks design={design} part={part} />
    </>
  );
};

export { PartPage };
