// A level may be built only of the levels its built-of list allows, checked from what each element is built of.
import { describe, expect, it } from 'vitest';
import { checkBuiltOf } from './built-of.ts';

const LEVELS = [
  { builtOf: [], id: 'foundations' },
  { builtOf: ['foundations'], id: 'primitives' },
  { builtOf: ['foundations', 'primitives', 'components'], id: 'components' },
  { builtOf: ['foundations', 'primitives', 'components'], id: 'widgets' },
  { builtOf: ['foundations', 'primitives', 'components', 'widgets'], id: 'layouts' },
  { builtOf: ['foundations', 'primitives', 'components', 'widgets', 'layouts'], id: 'screens' },
];

const ICON = { level: 'primitives', path: 'primitives/graphics/icon' };
const BUTTON = { level: 'components', path: 'components/actions/button' };
const BOX = { level: 'widgets', path: 'widgets/conversation/chat-box' };

const placeOf = ({ path }: { readonly path: string }): string => `${path}.tsx:1`;

const builtOf = (entries: Readonly<Record<string, readonly string[]>>): ReadonlyMap<string, readonly string[]> =>
  new Map(Object.entries(entries));

interface Case {
  readonly part: { readonly level: string; readonly path: string };
  readonly other: string;
  readonly count: number;
}

const CASES: Readonly<Record<string, Case>> = {
  'a component built of a component': { count: 0, other: 'components/actions/button', part: BUTTON },
  'a component built of a widget': { count: 1, other: 'widgets/conversation/chat-box', part: BUTTON },
  'a primitive built of a component': { count: 1, other: 'components/actions/button', part: ICON },
  'a widget built of a component': { count: 0, other: 'components/actions/button', part: BOX },
  'a widget built of a primitive': { count: 0, other: 'primitives/graphics/icon', part: BOX },
  'a widget holding a widget': { count: 1, other: 'widgets/conversation/chat-box', part: BOX },
};

describe('built of', () => {
  it.each(Object.entries(CASES))('refuses %s', (_name, { count, other, part }) => {
    const found = checkBuiltOf({
      builtOf: builtOf({ [part.path]: [other] }),
      levels: LEVELS,
      parts: [ICON, BUTTON, BOX],
      placeOf,
    });

    expect(found).toHaveLength(count);
  });

  it('takes what every element is built of together', () => {
    const found = checkBuiltOf({
      builtOf: builtOf({
        'components/actions/button': ['primitives/graphics/icon'],
        'widgets/conversation/chat-box': ['components/actions/button'],
      }),
      levels: LEVELS,
      parts: [ICON, BUTTON, BOX],
      placeOf,
    });

    expect(found).toStrictEqual([]);
  });
});
