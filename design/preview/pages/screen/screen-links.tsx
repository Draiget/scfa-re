// Where a screen stands among the others: what opens it, what it opens, where its ways end, and what it is built of.
import type { JSX } from 'preact';
import type { Design, ShownScreen } from '#preview/design.ts';
import { SCREENS } from '#preview/list/entries.ts';
import { LinkRow } from '#preview/pages/link-row.tsx';
import { linksTo } from '#preview/pages/links-to.ts';
import type { NamedLink } from '#preview/pages/links-to.ts';
import { linkToPart } from '#preview/pages/path-of-part.ts';
import { WordRow } from '#preview/pages/word-row.tsx';

interface ScreenLinksProperties {
  readonly design: Design;
  readonly screen: ShownScreen;
}

const partsIn = (parts: Design['parts'], own: readonly string[]): readonly NamedLink[] =>
  parts.filter(({ id }) => own.includes(id)).map((part) => linkToPart(part));

const ScreenLinks = ({
  design: { parts, screens },
  screen: { from, id, leadsTo, openedBy, parts: own },
}: ScreenLinksProperties): JSX.Element => {
  const others = screens.filter((one) => one.id !== from && one.leadsTo.some(({ to }) => to === id));
  const before = screens.filter((one) => one.id === from);
  return (
    <div>
      {openedBy === '' ? undefined : <WordRow head="Opened by">{openedBy}</WordRow>}
      <LinkRow head="Reached from" links={linksTo(SCREENS, [...before, ...others])} />
      <LinkRow
        head="Opens"
        links={linksTo(
          SCREENS,
          screens.filter((one) => one.from === id),
        )}
      />
      <LinkRow
        head="Leads to"
        links={linksTo(
          SCREENS,
          leadsTo.map(({ says, to }) => ({ id: to, name: says })),
        )}
      />
      <LinkRow head="Built of" links={partsIn(parts, own)} />
    </div>
  );
};

export { ScreenLinks };
