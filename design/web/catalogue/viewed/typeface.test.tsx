// The typeface is shown in every weight that the source names, each line drawn in the weight that it names.
import '#generated/foundations/tokens.css';
import { render } from 'preact';
import { describe, expect, it } from 'vitest';
import { design } from '#catalogue/design.ts';
import { typefaceShown } from '#catalogue/typeface.tsx';

const weights = design.foundations
  .flatMap(({ members }) => members)
  .flatMap(({ values }) => values)
  .filter(({ name }) => name.startsWith('weight-'));

describe('the typeface shown in itself', () => {
  it('has a line in each weight of the source', () => {
    const place = document.createElement('div');
    document.body.replaceChildren(place);
    render(typefaceShown(weights), place);
    const lines = [...place.querySelectorAll('p')];

    expect(lines.length).toBeGreaterThan(1);
    expect(lines.map((line) => getComputedStyle(line).fontWeight)).toStrictEqual(weights.map(({ text }) => text));
  });
});
