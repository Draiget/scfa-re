import { describe, expect, it } from 'vitest';
import { checkStyles } from './values.ts';
import type { TokenTypes } from './token-types.ts';

const tokens: TokenTypes = new Map([
  ['--surface-panel', 'color'],
  ['--base-white', 'raw'],
  ['--space-small', 'dimension'],
  ['--shadow-float', 'shadow'],
  ['--weight-bold', 'fontWeight'],
  ['--font-face', 'fontFamily'],
  ['--line-height-text', 'number'],
  ['--time-quick', 'duration'],
  ['--curve-out', 'cubicBezier'],
]);

const says = (text: string): readonly string[] =>
  checkStyles([{ name: 'part.css', text }], tokens).map((one) => one.says);

/** One planted fault for each kind of value, and for each way around a token. */
const declarations: readonly (readonly [kind: string, declaration: string])[] = [
  ['a colour as hex', 'color: #fff'],
  ['a colour by its name', 'color: white'],
  ['a colour as a function', 'color: rgb(1 2 3)'],
  ['a mixed colour', 'color: color-mix(in srgb, var(--surface-panel) 20%, transparent)'],
  ['a size', 'inline-size: 12px'],
  ['a share of the size', 'inline-size: 50%'],
  ['a size of the window', 'block-size: 100vh'],
  ['a space', 'padding: 4px'],
  ['a radius', 'border-radius: 6px'],
  ['a form of corners', 'corner-shape: bevel'],
  ['a border', 'border: 1px solid var(--surface-panel)'],
  ['a shadow', 'box-shadow: 0 1px 2px #000'],
  ['a gradient', 'background-image: linear-gradient(red, blue)'],
  ['an angle of a gradient', 'background-image: linear-gradient(45deg, var(--surface-panel), var(--surface-panel))'],
  ['a picture', 'background-image: url("picture.png")'],
  ['a typeface', 'font-family: Arial'],
  ['a size of writing', 'font-size: 13px'],
  ['a size of writing by a word', 'font-size: large'],
  ['a weight', 'font-weight: 700'],
  ['a weight by a word', 'font-weight: bold'],
  ['a height of a line', 'line-height: 1.4'],
  ['an opacity', 'opacity: .6'],
  ['a layer', 'z-index: 2'],
  ['a time', 'transition-duration: 120ms'],
  ['a curve', 'transition-timing-function: ease-out'],
  ['a short form that hides a time', 'transition: color 1s'],
  ['a filter', 'filter: brightness(1.2)'],
  ['a turn', 'rotate: 45deg'],
  ['a scale', 'scale: 1.1'],
  ['a transform', 'transform: scale(1.1)'],
  ['a proportion', 'aspect-ratio: 1'],
  ['a width of a line in a drawing', 'stroke-width: 2'],
  ['a light of a gradient in a drawing', 'stop-color: red'],
  ['a number inside a calculation', 'inline-size: calc(var(--space-small) * 2)'],
  ['a size inside a calculation', 'inline-size: calc(var(--space-small) + 1px)'],
  ['a missing token', 'color: var(--no-token)'],
  ['a missing token with a second value', 'color: var(--no-token, var(--surface-panel))'],
  ['a token with a second value', 'color: var(--surface-panel, #fff)'],
  ['a raw value', 'color: var(--base-white)'],
  ['a token of another type', 'color: var(--space-small)'],
  ['a custom property', '--own: 1px'],
  ['small letters by CSS', 'text-transform: lowercase'],
  ['a capital for each word', 'text-transform: capitalize'],
  ['letters as wide as a sign', 'text-transform: full-width'],
  ['two forms of letters at once', 'text-transform: uppercase full-width'],
  ['a token in place of the form of letters', 'text-transform: var(--space-small)'],
  ['a part that two fingers magnify the page on', 'touch-action: pinch-zoom'],
  ['a part that two taps magnify the page on', 'touch-action: auto'],
  ['a property that nobody sorted', 'mask-image: none'],
  ['a panel at another anchor', 'position-anchor: --other'],
  ['a panel at a side that no panel takes', 'position-area: top'],
  ['an override', 'color: var(--surface-panel) !important'],
];

const sheets: readonly (readonly [kind: string, text: string])[] = [
  ['a written width in a condition', '@media (width < 600px) { .part { display: none; } }'],
  ['a written width in a condition of a container', '@container (min-width: 600px) { .part { display: none; } }'],
  ['a condition on a feature that nobody sorted', '@supports (display: masonry) { .part { display: none; } }'],
  ['another style sheet', '@import "other.css";'],
  ['a typeface of its own', '@font-face { font-family: inherit; }'],
  ['a step of a movement in numbers', '@keyframes rise { 30% { opacity: 0; } }'],
  ['a comment that would switch the check off', '/* biome-ignore all: x */ .part { color: #fff; }'],
];

describe('checkStyles', () => {
  it('a style sheet made of tokens and permitted words passes', () => {
    const text = `
    .part {
      display: flex;
      color: var(--surface-panel);
      padding: 0 var(--space-small);
      inline-size: calc(var(--space-small) + var(--space-small));
      background-image: linear-gradient(var(--surface-panel), var(--surface-panel));
      grid-template-columns: repeat(auto-fill, minmax(0, 1fr));
      transition-property: color, opacity;
      transition-duration: var(--time-quick);
      text-transform: uppercase;
    }
    .part::before { content: ""; }
    @media (hover: hover) { .part:hover { box-shadow: var(--shadow-float); } }
    @keyframes rise { from { opacity: 0; } to { translate: 0; } }
    .part { animation-name: rise; text-transform: none; }
    @supports (position-area: block-end) { .pressed { anchor-name: --pressed; }
    .panel { position-anchor: --pressed; position-area: block-end span-inline-end; position-try-fallbacks: flip-block; } }`;

    expect(says(text)).toStrictEqual([]);
  });

  it.each(declarations)('refuses %s', (_kind, declaration) => {
    expect(says(`.part { ${declaration}; }`)).not.toHaveLength(0);
  });

  it.each(sheets)('refuses %s', (_kind, text) => {
    expect(says(text)).not.toHaveLength(0);
  });
});
