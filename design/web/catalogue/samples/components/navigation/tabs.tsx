// The pages between which the tabs lead.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const pages = [
  { label: texts['players/title'], value: 'who' },
  { label: texts['rules/game-options'], value: 'rules' },
  { label: texts['players/chat'], value: 'chat' },
] as const;

const sample: Sample = {
  control: { name: texts['rules/game-options'], role: 'tab' },
  given: { tabs: pages, value: 'who' },
  scenes: {
    'The last page is shown': { given: { value: 'chat' } },
    'Two pages': { given: { tabs: [pages[0], pages[1]] } },
  },
};

export { sample };
