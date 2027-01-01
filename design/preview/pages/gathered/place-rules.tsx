// Whether something new belongs in this level or group: the question of a level, and for a group when to add one there and
// What lies elsewhere instead.
import type { JSX } from 'preact';
import type { Design } from '#preview/design.ts';
import type { PageOfDesign } from '#preview/pages/page-of.ts';
import { PageSection } from '#preview/pages/page-section.tsx';
import { WordRow } from '#preview/pages/word-row.tsx';

interface PlaceRulesProperties {
  readonly design: Design;
  readonly page: PageOfDesign;
}

const PlaceRules = ({ design: { levels }, page }: PlaceRulesProperties): JSX.Element | undefined => {
  if (page.kind === 'group') {
    return (
      <PageSection head="What belongs here">
        <WordRow head="Here">{page.group.addWhen}</WordRow>
        <WordRow head="Elsewhere">{page.group.instead}</WordRow>
      </PageSection>
    );
  }
  if (page.kind !== 'level') {
    return undefined;
  }
  const { builtOf, question } = page.level;
  const below = levels.filter(({ id }) => builtOf.includes(id)).map(({ name }) => name);
  return (
    <PageSection head="What belongs here">
      <WordRow head="Question">{question}</WordRow>
      <WordRow head="Built of">{below.length === 0 ? 'Nothing below it' : below.join(', ')}</WordRow>
    </PageSection>
  );
};

export { PlaceRules };
