// The page of a screen that cannot be shown yet: its empty frame says how far it is, and below stands what it has to be.
import './screen-pages.css';
import type { JSX } from 'preact';
import type { Design, ShownScreen } from '#preview/design.ts';
import { Meanings } from '#preview/pages/meanings.tsx';
import { PageHead } from '#preview/pages/page-head.tsx';
import { PageSection } from '#preview/pages/page-section.tsx';
import { WordRow } from '#preview/pages/word-row.tsx';
import { Stub } from '#preview/screen/state/stub.tsx';
import { ScreenLinks } from './screen-links.tsx';

interface StubPageProperties {
  readonly design: Design;
  readonly screen: ShownScreen;
}

const NOTICE = 'This screen is in development';

const StubPage = ({ design, screen }: StubPageProperties): JSX.Element => (
  <div class="preview-stub-page">
    <PageHead name={screen.name} says={NOTICE} />
    <Stub state="Not done" />
    <PageSection head="What it will be">
      <WordRow head="Purpose">{screen.says}</WordRow>
      <ScreenLinks design={design} screen={screen} />
    </PageSection>
    {screen.modes.map(({ answers, id, says }) => (
      <Meanings all={answers} head={says} key={id} />
    ))}
  </div>
);

export { StubPage };
