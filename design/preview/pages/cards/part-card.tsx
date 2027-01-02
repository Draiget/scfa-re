// A part as a card, at work in its picture. One that is as wide as a screen has the room of two.
import type { JSX } from 'preact';
import type { Design, ShownPart } from '#preview/design.ts';
import { PageCard } from './page-card.tsx';
import { PartPicture } from './part-picture.tsx';
import { pathOfPart } from '#preview/pages/path-of-part.ts';

interface PartCardProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly part: ShownPart;
}

const WIDE: ReadonlySet<string> = new Set(['column', 'whole']);

const PartCard = ({ design, options, part }: PartCardProperties): JSX.Element => {
  const { layout, name, says } = part;
  return (
    <PageCard isWide={WIDE.has(layout)} name={name} path={pathOfPart(part)} says={says}>
      <PartPicture design={design} options={options} part={part} />
    </PageCard>
  );
};

export { PartCard };
