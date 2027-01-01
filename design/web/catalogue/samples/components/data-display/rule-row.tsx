// A line of the rules. It says how much is changed only when something is.
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  follows: ({ changed }) => ({
    value: changed === true ? filled(texts['rules/changed'], { count: 3 }) : texts['rules/none'],
  }),
  given: { sign: 'cog' },
  layout: 'column',
  scenes: {
    Mods: {
      given: {
        changed: true,
        more: undefined,
        sign: 'box',
        title: texts['rules/mods'],
        value: filled(texts['rules/in-use'], { count: 2 }),
      },
    },
    'Unit restrictions': {
      given: {
        more: undefined,
        sign: 'lock',
        title: texts['rules/unit-restrictions'],
        value: texts['rules/all-allowed'],
      },
    },
  },
};

export { sample };
