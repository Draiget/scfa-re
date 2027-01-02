// The page of what gathers others: they stand as cards, those of each group under its head.
import type { JSX } from 'preact';
import { pagesIn } from '#preview/areas/areas.ts';
import type { Design } from '#preview/design.ts';
import type { Entry } from '#preview/list/entries.ts';
import { CardGroup } from '#preview/pages/cards/card-group.tsx';
import { EntryCard } from '#preview/pages/cards/entry-card.tsx';
import { PageHead } from '#preview/pages/page-head.tsx';
import type { PageOfDesign } from '#preview/pages/page-of.ts';
import { NothingYet } from './nothing-yet.tsx';
import { PlaceRules } from './place-rules.tsx';

interface GatheredPageProperties {
  readonly design: Design;
  readonly entry: Entry;
  readonly options: Readonly<Record<string, string>>;
  readonly page: PageOfDesign;
  /** What is found here. */
  readonly says?: string | undefined;
}

/** A screen that opens windows is a page like they are. */
const isGroup = ({ common }: Entry): boolean => common !== undefined;

const GatheredPage = ({ design, entry, options, page, says }: GatheredPageProperties): JSX.Element => {
  const { entries, name } = entry;
  const cardsOf = (pages: readonly Entry[]): readonly JSX.Element[] =>
    pages.map((one) => <EntryCard design={design} entry={one} key={one.key} options={options} />);
  const single = cardsOf(pagesIn(entries.filter((one) => !isGroup(one))));
  return (
    <div class="preview-groups">
      <PageHead name={name} says={says} />
      {entries.length === 0 ? <NothingYet /> : undefined}
      {single.length === 0 ? undefined : <ul class="preview-cards">{single}</ul>}
      {entries
        .filter((one) => isGroup(one))
        .map(({ common, entries: inside, key, name: head, path }) => (
          <CardGroup key={key} name={head} path={path} says={common}>
            {cardsOf(pagesIn(inside).filter((one) => !isGroup(one)))}
          </CardGroup>
        ))}
      <PlaceRules design={design} page={page} />
    </div>
  );
};

export { GatheredPage };
