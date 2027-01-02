// A field of the host window, with its explanation and without one.
import { Field } from '#parts/components/input/field/field.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import type { ComponentChild } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const field = (changes: { readonly label: string }): ComponentChild => h(Field, { ...changes, onChange: nothing });

const sample: Sample = {
  given: {
    caption: texts['games/title'],
    children: field({ label: texts['games/title'] }),
    explanation: texts['games/where-on-pc'],
  },
  layout: 'column',
  scenes: {
    Password: { given: { caption: texts['games/password'], children: field({ label: texts['games/password'] }) } },
    'Without an explanation': {
      given: {
        caption: texts['games/title'],
        children: field({ label: texts['games/title'] }),
        explanation: undefined,
      },
    },
  },
};

export { sample };
