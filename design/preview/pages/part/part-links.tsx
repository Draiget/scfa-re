// What a part is built of, and the parts and screens that it is used in.
import type { JSX } from 'preact';
import type { Design, ShownPart } from '#preview/design.ts';
import { SCREENS } from '#preview/list/entries.ts';
import { LinkRow } from '#preview/pages/link-row.tsx';
import { linksTo } from '#preview/pages/links-to.ts';
import type { NamedLink } from '#preview/pages/links-to.ts';
import { PageSection } from '#preview/pages/page-section.tsx';
import { linkToPart } from '#preview/pages/path-of-part.ts';

interface PartLinksProperties {
  readonly design: Design;
  readonly part: ShownPart;
}

const builtOf = ({ design: { parts }, part: { madeOf } }: PartLinksProperties): readonly NamedLink[] =>
  parts.filter((one) => madeOf.includes(one.id)).map((one) => linkToPart(one));

const usedIn = ({ design: { parts, screens }, part: { id } }: PartLinksProperties): readonly NamedLink[] => [
  ...parts.filter((one) => one.madeOf.includes(id)).map((one) => linkToPart(one)),
  ...linksTo(
    SCREENS,
    screens.filter((one) => one.parts.includes(id)),
  ),
];

const PartLinks = (shown: PartLinksProperties): JSX.Element => (
  <PageSection head="Where it belongs">
    <LinkRow head="Built of" links={builtOf(shown)} />
    <LinkRow head="Used in" links={usedIn(shown)} />
  </PageSection>
);

export { PartLinks };
