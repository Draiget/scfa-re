// A page of the list as a card, by what it shows: a part, a screen, or what has only words to say.
import type { JSX } from 'preact';
import type { Design } from '#preview/design.ts';
import type { Entry } from '#preview/list/entries.ts';
import { pageOf } from '#preview/pages/page-of.ts';
import { PageCard } from './page-card.tsx';
import { PartCard } from './part-card.tsx';
import { ScreenCard } from './screen-card.tsx';

interface EntryCardProperties {
  readonly design: Design;
  readonly entry: Entry;
  readonly options: Readonly<Record<string, string>>;
}

const EntryCard = ({ design, entry: { name, path = '' }, options }: EntryCardProperties): JSX.Element => {
  const page = pageOf(design, path);
  if (page.kind === 'screen') {
    return <ScreenCard design={design} options={options} screen={page.screen} />;
  }
  if (page.kind === 'part') {
    return <PartCard design={design} options={options} part={page.part} />;
  }
  return <PageCard name={name} path={path} says={page.kind === 'foundation' ? page.file.says : ''} />;
};

export { EntryCard };
