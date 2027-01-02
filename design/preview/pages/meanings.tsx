// Names, and behind each in a sentence what it means, all on the same two lines.
import type { JSX } from 'preact';
import type { Meaning } from '#preview/design.ts';
import { PageSection } from './page-section.tsx';

interface MeaningsProperties {
  readonly all: readonly Meaning[];
  readonly head: string;
}

const Meanings = ({ all, head }: MeaningsProperties): JSX.Element | undefined => {
  const lines = all.map(({ id, says }) => (
    <div key={id}>
      <dt>{id}</dt>
      <dd>{says}</dd>
    </div>
  ));
  return lines.length === 0 ? undefined : (
    <PageSection head={head}>
      <dl class="preview-meanings">{lines}</dl>
    </PageSection>
  );
};

export { Meanings };
