// The mathematics of colours that the gates need. Colour.js measures; what lies over what is worked out here.
import Color from 'colorjs.io';
import type { Colour } from './values.ts';

/** What the eye gets when a colour lies over another one, which hides everything behind it. */
const over = (top: Colour, below: Colour): Colour => {
  const [red, green, blue, seen] = top;
  const laid = (part: number, behind: number): number => part * seen + behind * (1 - seen);
  return [laid(red, below[0]), laid(green, below[1]), laid(blue, below[2]), 1];
};

const brighter = ([red, green, blue, seen]: Colour, by: number): Colour => [
  Math.min(1, red * by),
  Math.min(1, green * by),
  Math.min(1, blue * by),
  seen,
];

const measured = ([red, green, blue]: Colour): Color => new Color('srgb', [red, green, blue]);

const contrastOf = (one: Colour, other: Colour): number => measured(one).contrast(measured(other), 'WCAG21');

const distanceOf = (one: Colour, other: Colour): number => measured(one).deltaE(measured(other), '2000');

export { brighter, contrastOf, distanceOf, over };
