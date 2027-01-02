import { describe, expect, it } from 'vitest';
import { checkRepeating } from './repeating.ts';

const STILL = new Set(['--beat-breath']);

const says = (text: string): readonly string[] =>
  checkRepeating([{ name: 'part.css', text }], STILL).map((one) => one.says);

const saysAll = (files: readonly { readonly name: string; readonly text: string }[]): readonly string[] =>
  checkRepeating(files, STILL).map((one) => one.says);

const sheet = (change: string, time: string): string => `
  .part { animation-name: call; animation-duration: ${time}; }
  .part:hover { animation-iteration-count: infinite; }
  @media (hover: hover) { @keyframes call { from { opacity: 0; } to { ${change}: 0; } } }`;

/** One for each way in which a repeated change costs the player more than it gives. */
const faults: readonly (readonly [kind: string, text: string, said: string])[] = [
  ['a size', sheet('inline-size', 'var(--beat-breath)'), 'inline-size'],
  ['a place', sheet('inset', 'var(--beat-breath)'), 'inset'],
  ['a colour', sheet('color', 'var(--beat-breath)'), 'color'],
  ['a ground', sheet('background-color', 'var(--beat-breath)'), 'background-color'],
  ['a filter', sheet('filter', 'var(--beat-breath)'), 'filter'],
  ['a time that goes on with less motion', sheet('opacity', 'var(--time-other)'), '--time-other'],
  ['the second of two times', sheet('opacity', 'var(--beat-breath), var(--time-other)'), '--time-other'],
  ['a time by hand', sheet('opacity', '1s'), '1s'],
];

describe('checkRepeating', () => {
  it.each(['opacity', 'transform', 'translate', 'scale', 'rotate', 'box-shadow'])('lets %s repeat', (change) => {
    expect(says(sheet(change, 'var(--beat-breath)'))).toStrictEqual([]);
  });

  it.each(faults)('refuses %s', (_kind, text, said) => {
    const found = says(text);

    expect(found).toHaveLength(1);
    expect(found[0]).toMatch(new RegExp(`^${said} `, 'u'));
  });

  it('judges the keyframes and times of a sheet whose sister sheet repeats, in the same part', () => {
    const keyframes = `
      .part { animation-duration: var(--time-other); }
      @keyframes call { from { opacity: 0; } to { inline-size: 0; } }`;
    const counting = `.part:hover { animation-iteration-count: infinite; }`;

    const found = saysAll([
      { name: 'web/parts/foo/part.module.css', text: keyframes },
      { name: 'web/parts/foo/other.css', text: counting },
    ]);

    expect(found.map((said) => said.split(' ')[0])).toStrictEqual(['inline-size', '--time-other']);
  });

  it('does not judge the keyframes of another part for a repetition elsewhere', () => {
    const keyframes = `@keyframes call { from { opacity: 0; } to { inline-size: 0; } }`;
    const counting = `.part:hover { animation-iteration-count: infinite; }`;

    expect(
      saysAll([
        { name: 'web/parts/foo/part.module.css', text: keyframes },
        { name: 'web/parts/bar/other.css', text: counting },
      ]),
    ).toStrictEqual([]);
  });

  it('leaves alone what runs once', () => {
    const once = sheet('inline-size', 'var(--time-other)').replace('animation-iteration-count: infinite;', '');

    expect(says(once)).toStrictEqual([]);
  });
});
