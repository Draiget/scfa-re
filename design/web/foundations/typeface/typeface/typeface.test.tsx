// Every weight of the typeface is there, and has each letter that the design's own words need and that a player can type.
import { texts } from '#generated/foundations/values.ts';
import '#generated/foundations/typeface.css';
import { describe, expect, it } from 'vitest';

/** What a keyboard types without another language, and so the names of the players. */
const TYPED = ' !"#$%&\'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~';
/** The dash of an empty choice, and the dots of words that are too long. */
const ADDED = '\u2013\u2026';
const LETTERS = new Set([TYPED, ADDED, ...Object.values(texts)].join(''));
/** So many of one letter that a difference of a part of a pixel is seen. */
const REPEATED = 100;

const widthOf = (letter: string, font: string): number => {
  const pen = document.createElement('canvas').getContext('2d');
  if (pen === null) {
    throw new Error('the browser cannot measure letters');
  }
  const before = pen.font;
  pen.font = font;
  // A canvas passes over a font that it cannot read, without a word.
  if (pen.font === before) {
    throw new Error(`the browser cannot read the font ${font}`);
  }
  return pen.measureText(letter.repeat(REPEATED)).width;
};

/** Where a typeface lacks a letter, the browser takes it from the next one; so its width changes with the next one. */
const lettersThatLack = (family: string, weight: string, style: string): readonly string[] =>
  [...LETTERS].filter((letter) => {
    const [first, second] = ['monospace', 'serif'].map((next) =>
      widthOf(letter, `${style} ${weight} 20px "${family}", ${next}`),
    );
    return first !== second;
  });

/** The faces that the browser takes for words of this weight, leaning or not. */
const takenFor = async (font: string): Promise<readonly FontFace[]> => await document.fonts.load(font);

/** A face leans when the browser takes it for leaning words alone. */
const faces = await Promise.all(
  [...document.fonts].map(async (face) => {
    const family = face.family.replaceAll('"', '');
    const words = `${face.weight} 20px "${family}"`;
    const [leaning, upright] = await Promise.all([takenFor(`italic ${words}`), takenFor(words)]);
    const faceStyle = leaning.includes(face) && !upright.includes(face) ? 'italic' : 'normal';
    return { face, faceStyle, family, weight: face.weight };
  }),
);

describe('the typeface', () => {
  it('has a file for more than one weight and for the italic face', () => {
    expect(faces.length).toBeGreaterThan(1);
    expect(faces.filter(({ faceStyle }) => faceStyle === 'italic').length).toBeGreaterThan(0);
  });

  it.each(faces)('has every letter in weight $weight as $faceStyle', async ({ face, faceStyle, family, weight }) => {
    expect.hasAssertions();

    await face.load();

    expect(face.status).toBe('loaded');
    expect(lettersThatLack(family, weight, faceStyle)).toStrictEqual([]);
    // The same look at a typeface that nobody has finds each letter, so it would find one here.
    expect(lettersThatLack('No such typeface', weight, faceStyle)).toStrictEqual([...LETTERS]);
  });
});
