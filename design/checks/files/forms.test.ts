// A file that no check reads, or that stands in the wrong place for its form, and a look written into a page, are refused.
import { describe, expect, it } from 'vitest';
import { checkForms } from './forms.ts';

const ALLOWED =
  'no check reads this form of file at this path; allowed: .css, .html, .json, .jsonc, .md, .ts, .tsx, .ttf in source/foundations/typeface/, source/foundations/typeface/OFL.txt, .gitignore, .ignore';

describe('checkForms', () => {
  it('lets the forms of the design through', () => {
    const names = [
      'web/part.tsx',
      'web/part.module.css',
      'source/foundations/typeface/Exo2-SemiBold.ttf',
      'source/foundations/typeface/OFL.txt',
      '.gitignore',
      '.ignore',
    ];

    expect(checkForms(names, [{ name: 'ui/index.html', text: '<div id="index"></div>' }])).toStrictEqual([]);
  });

  it.each([
    'web/part.js',
    'web/part.mjs',
    'web/part.jsx',
    'web/part.scss',
    'checks/part.cts',
    'web/face.woff2',
    'web/face.ttf',
    'source/foundations/typeface/OFL.txt.bak',
    'web/OFL.txt',
    'web/notes.txt',
    'web/.hidden',
    'web/.ignore',
    'web/.gitignore',
    '.env',
    'noext',
  ])('refuses %s', (name) => {
    expect(checkForms([name], [])).toStrictEqual([{ place: name, says: ALLOWED }]);
  });

  it.each(['<style>p { color: red }</style>', '<p style="color: red">', '<p\n  STYLE = "color: red">'])(
    'refuses a page with %s',
    (text) => {
      expect(checkForms([], [{ name: 'ui/index.html', text }])).toHaveLength(1);
    },
  );

  it.each(['<svg><rect fill="red" /></svg>', '<svg><path stroke="red" /></svg>', '<svg><circle color="red" /></svg>'])(
    'refuses a page whose elements carry the look %s',
    (text) => {
      expect(checkForms([], [{ name: 'web/index.html', text }])).toHaveLength(1);
    },
  );

  it.each([
    '<!-- <style>p { color: red }</style> <p style="color: red"> --><div id="index"></div>',
    String.raw`<script>const words = "<p style=\"color: red\">";</script><div id="index"></div>`,
    '<p>1 < 2, and the words style="x" in running text</p>',
  ])('lets markup words that are no markup through: %s', (text) => {
    expect(checkForms([], [{ name: 'web/index.html', text }])).toStrictEqual([]);
  });
});
