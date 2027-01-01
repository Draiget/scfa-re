// The panel with its head.
import { Title } from '#parts/components/data-display/title/title.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';
import { nothing } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { children: <Title onClose={nothing} text={texts['players/title']} /> },
  layout: 'column',
};

export { sample };
