// A link to a part from before the levels leads to the page that it has today, and every other address stays as it is.
import { describe, expect, it } from 'vitest';
import type { ShownPart } from '#preview/design.ts';
import { pathToday } from './path-of-part.ts';

const BUTTON: ShownPart = {
  events: [],
  group: 'actions',
  id: 'button',
  layout: 'row',
  level: 'components',
  madeOf: [],
  name: 'Button',
  properties: [],
  rules: [],
  says: '',
  where: '',
};

describe('the address of a part', () => {
  it.each([
    ['button', 'components/button'],
    ['parts/button', 'components/button'],
    ['components/button', 'components/button'],
    ['widgets/button', 'widgets/button'],
    ['parts/none', 'parts/none'],
    ['screens/room', 'screens/room'],
    ['', ''],
  ])('"%s" is "%s" today', (before, today) => {
    expect(pathToday({ parts: [BUTTON] }, before)).toBe(today);
  });
});
