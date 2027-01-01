// The tags of a game: a friend inside, a password, another featured game and mods.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = {
  given: { modCount: 2 },
  scenes: {
    'A friend inside': { given: { friend: true } },
    'Client-server, one mod': {
      given: {
        clientServer: true,
        featured: texts['games/faf-develop'],
        modCount: 1,
        modName: texts['samples/computer'],
      },
    },
    Locked: { given: { locked: true } },
  },
};

export { sample };
