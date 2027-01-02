// The laid-out tree: every screen stands once, no two screens overlap, and no two lines cross.
import { describe, expect, it } from 'vitest';
import type { ShownScreen } from '#preview/design.ts';
import { NODE_HEIGHT, NODE_WIDTH, layoutTree } from './map-layout.ts';
import type { LaidEdge, LaidNode, Point } from './map-layout.ts';
import { mapOf } from './map-of.ts';
import type { Place } from './map-of.ts';

const screen = (id: string, from: string | undefined, kind = 'screen'): ShownScreen => ({
  from,
  id,
  isDrawn: false,
  kind,
  leadsTo: [],
  modes: [],
  name: id,
  openedBy: '',
  parts: [],
  says: id,
  words: [],
});

// The screens of the design as they stand, id:the screen that opens it:kind, with `~` for the main menu and
// `s`, `w` and `x` for a screen, a window and a section; windows stand over their screen, not in the tree.
const REAL =
  'main-menu,play:~:x,ranks:~:x,talk:~:x,vault:~:x,account:~:w,battle:~:s,changelog:~:s,news:~:s,events:news:s,links:news:s,notifications:~:w,profile:account:s,quit:~:w,replays:~:s,report:~:s,server:account:w,settings:~:s,units:~:s,campaign:play:s,games:play:s,lan:play:s,matchmaking:play:s,room:play:s,saved-games:play:s,training:play:s,ratings:ranks:s,tournaments:ranks:s,chat:talk:s,contacts:talk:s,map-vault:vault:s,mod-vault:vault:s,about-map:room:w,colour:room:w,faction:room:w,faf-news:room-look:w,fill:room:w,game-filters:games:w,host:games:w,host-map:host:w,invite:room:w,joining:games:w,leave:room:w,load-game:room:w,map-filters:room-maps:w,missing-files:games:w,observers:room:w,password:games:w,player:games:w,player-links:room:w,presets:room:w,random-map:room-maps:w,room-look:room:w,room-maps:room:w,room-mods:room:w,room-title:room:w,rule-values:room:w,rules:room:w,save-preset:presets:w,seat:room:w,start:room:w,team:room:w,teams:room:w';

const realScreens = (): readonly ShownScreen[] =>
  REAL.split(',').map((part) => {
    const [id, from, kind] = part.split(':');
    const parent = from === '~' ? 'main-menu' : from;
    let kindName = 'screen';
    if (kind === 'w') {
      kindName = 'window';
    }
    if (kind === 'x') {
      kindName = 'section';
    }
    return screen(id ?? '', parent, kindName);
  });

interface Seg {
  readonly first: Point;
  readonly second: Point;
}

const segmentsOf = (edge: LaidEdge): readonly Seg[] =>
  edge.points.flatMap((point, index) => {
    const next = edge.points[index + 1];
    return next === undefined ? [] : [{ first: point, second: next }];
  });

const within = (value: number, one: number, other: number): boolean =>
  value >= Math.min(one, other) && value <= Math.max(one, other);

/** Two straight parts of lines, horizontal or vertical, meet or cross. */
const meets = (one: Seg, two: Seg): boolean => {
  const oneUpright = one.first.x === one.second.x;
  const twoUpright = two.first.x === two.second.x;
  if (oneUpright && twoUpright) {
    return (
      one.first.x === two.first.x &&
      within(one.first.y, two.first.y, two.second.y) &&
      within(two.first.y, one.first.y, one.second.y)
    );
  }
  if (!oneUpright && !twoUpright) {
    return (
      one.first.y === two.first.y &&
      within(one.first.x, two.first.x, two.second.x) &&
      within(two.first.x, one.first.x, one.second.x)
    );
  }
  const upright = oneUpright ? one : two;
  const flat = oneUpright ? two : one;
  return (
    within(upright.first.x, flat.first.x, flat.second.x) && within(flat.first.y, upright.first.y, upright.second.y)
  );
};

const crossesOf = (oneEdge: LaidEdge, twoEdge: LaidEdge): boolean => {
  if (oneEdge.from === twoEdge.from) {
    return false;
  }
  for (const segOne of segmentsOf(oneEdge)) {
    for (const segTwo of segmentsOf(twoEdge)) {
      if (meets(segOne, segTwo)) {
        return true;
      }
    }
  }
  return false;
};

const overlapsOf = (nodes: readonly LaidNode[]): readonly string[] => {
  const problems: string[] = [];
  for (const [index, one] of nodes.entries()) {
    for (const two of nodes.slice(index + 1)) {
      if (
        one.x < two.x + NODE_WIDTH &&
        two.x < one.x + NODE_WIDTH &&
        one.y < two.y + NODE_HEIGHT &&
        two.y < one.y + NODE_HEIGHT
      ) {
        problems.push(`overlap ${one.place.screen.id} ${two.place.screen.id}`);
      }
    }
  }
  return problems;
};

/** No screen stands twice, no two screens overlap, and lines of different screens never meet. */
const expectClean = (places: readonly Place[]): void => {
  const layout = layoutTree(places);
  const problems: string[] = [...overlapsOf(layout.nodes)];
  if (new Set(layout.nodes.map(({ place }) => place.screen.id)).size !== layout.nodes.length) {
    problems.push('a screen stands twice');
  }
  for (const [index, oneEdge] of layout.edges.entries()) {
    for (const twoEdge of layout.edges.slice(index + 1)) {
      if (crossesOf(oneEdge, twoEdge)) {
        problems.push(`cross ${oneEdge.to} ${twoEdge.to}`);
      }
    }
  }

  expect(problems).toStrictEqual([]);
};

const MADE = 300;
const SEED = 12_345;
const MULTIPLIER = 1_103_515_245;
const MODULUS = 2_147_483_648;
const WINDOW_EVERY = 7;

const madeScreens = (shape: 'wide' | 'chain' | 'mixed'): readonly ShownScreen[] => {
  let seed = SEED;
  return Array.from({ length: MADE }, (_unused, index) => {
    let parent = 0;
    if (shape === 'chain') {
      parent = index - 1;
    }
    if (shape === 'mixed') {
      seed = (seed * MULTIPLIER + SEED) % MODULUS;
      parent = Math.floor((seed / MODULUS) * index);
    }
    const kind = shape === 'mixed' && index % WINDOW_EVERY === WINDOW_EVERY - 1 ? 'window' : 'screen';
    return screen(`made-${index}`, index === 0 ? undefined : `made-${parent}`, kind);
  });
};

describe('the laid-out tree', () => {
  it('stands every screen of the design once, with no lines crossing and no screens overlapping', () => {
    const places = mapOf(realScreens());

    expect(layoutTree(places).nodes).toHaveLength(realScreens().filter(({ kind }) => kind !== 'window').length);

    expectClean(places);
  });

  it('holds for 300 made screens, wide, in a chain, and mixed with windows', () => {
    for (const shape of ['wide', 'chain', 'mixed'] as const) {
      expect(madeScreens(shape)).toHaveLength(MADE);

      expectClean(mapOf(madeScreens(shape)));
    }
  });
});
