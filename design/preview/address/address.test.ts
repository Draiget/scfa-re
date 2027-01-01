// An address is read and written the same way, wherever the preview lies.
import { describe, expect, it } from 'vitest';
import { completed, readAddress, takenOver, writeAddress } from './address.ts';

const KNOWN = [
  { answers: ['uef', 'aeon'], id: 'faction' },
  { answers: ['tv', 'fhd', 'ipad'], id: 'screen', usual: 'fhd' },
];

const START = 'http://127.0.0.1:5179/';
const ROOTS = [START, 'https://example.org/below/preview/'];

const BUTTON = { options: { faction: 'aeon' }, path: 'components/button' };

describe('an address', () => {
  it.each([...ROOTS, 'file:///home/index.html'])('is read as it was written below %s', (root) => {
    expect(readAddress(writeAddress(BUTTON, root, KNOWN), root)).toStrictEqual(BUTTON);
    expect(readAddress(writeAddress({ options: {}, path: '' }, root, KNOWN), root)).toStrictEqual({
      options: {},
      path: '',
    });
  });

  it.each(ROOTS)('of a folder is the page of that folder below %s', (root) => {
    for (const end of ['', '/', '/index.html']) {
      expect(readAddress(`${root}parts/button${end}`, root).path).toBe('parts/button');
    }

    expect(readAddress(`${root}index.html`, root).path).toBe('');
  });

  it('outside the root is no page below it', () => {
    const [, root = ''] = ROOTS;

    expect(readAddress('https://example.org/below/previews/button', root).path).toBe('below/previews/button');
    expect(readAddress('https://example.org/below/preview', root).path).toBe('');
  });

  it('from before the pages leads to the page by its name alone', () => {
    expect(readAddress(`${START}#part=button&faction=aeon`, START)).toStrictEqual({
      options: { faction: 'aeon' },
      path: 'button',
    });
  });

  it('bears only what differs from what stands when nobody chose', () => {
    const options = { faction: 'uef', screen: 'fhd', wrong: 'yes' };

    expect(writeAddress({ options, path: 'tree' }, START, KNOWN)).toBe(`${START}tree`);
    expect(completed({ faction: 'nobody' }, KNOWN)).toStrictEqual({ faction: 'uef', screen: 'fhd' });
  });
});

describe('another page', () => {
  it('takes over what was picked for the design, and nothing that was picked for the open page alone', () => {
    const known = [...KNOWN, { answers: ['fit', 'real'], id: 'scale', isOfPage: true }];

    expect(takenOver({ faction: 'aeon', scale: 'real', screen: 'tv' }, known)).toStrictEqual({
      faction: 'aeon',
      screen: 'tv',
    });
  });
});
