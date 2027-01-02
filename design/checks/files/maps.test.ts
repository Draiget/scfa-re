// A file that no map can list is refused, and a map has a line for each file.
import { describe, expect, it } from 'vitest';
import { checkTopics, mapFiles } from './maps.ts';

const TOLD = { name: 'preview/bar.ts', text: '// The bar. It stands on top.\n' };

describe('checkTopics', () => {
  it.each([
    ['says what it holds', TOLD, 0],
    ['says nothing', { ...TOLD, text: 'const bar = 1;\n' }, 1],
    ['lies where no map is', { ...TOLD, name: 'elsewhere/bar.ts' }, 1],
  ])('judges a file that %s', (_name, file, count) => {
    expect(checkTopics([file])).toHaveLength(count);
  });
});

describe('mapFiles', () => {
  it('gives a file to the deepest map alone', () => {
    const page = { name: 'source/screens/room.json', text: `{ "$description": "Where a game is prepared" }` };
    const groups = {
      name: 'source/groups.json',
      text: JSON.stringify({
        levels: [
          {
            'built-of': [],
            groups: [],
            id: 'screens',
            name: 'Screens',
            question: 'Fills the window?',
            says: 'Whole screens',
          },
        ],
      }),
    };

    const maps = mapFiles([page, groups]);

    expect(maps.map(({ name }) => name)).toContain('source/screens/README.md');
    expect(maps.find(({ name }) => name === 'source/screens/README.md')?.text).toContain('Fills the window?');
    expect(maps.find(({ name }) => name === 'source/README.md')?.text).not.toContain('room.json');
  });

  it('changes when a file comes', () => {
    const [one] = mapFiles([TOLD]);
    const [two] = mapFiles([TOLD, { name: 'preview/foot.ts', text: '// The foot.\n' }]);

    expect(one?.text).toContain('- `bar.ts`: The bar');
    expect(one?.text).not.toContain('foot.ts');
    expect(two?.text).toContain('- `foot.ts`: The foot');
  });
});
