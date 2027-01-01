// The whole room on the screens that it is played on: all of it is seen, nothing covers anything else, and where the
// Glass has a camera or round corners only the ground lies below them.
import { h, render } from 'preact';
import { describe, expect, it, onTestFinished } from 'vitest';
import { cdp, page } from 'vitest/browser';
import { PIXEL, boxOf, isWithin, seenOf, wordsIn, writtenOverIn } from '#testing/boxes.ts';
import type { Box } from '#testing/boxes.ts';
import { coveringIn, nameOf, piecesIn } from '#testing/pieces.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import type { Screen } from '#testing/listed-screens.ts';
import stage from '#catalogue/stage.module.css';
import head from '#parts/widgets/bars/room-head/room-head.module.css';
import { HeldRoom } from './held-room.tsx';
import type { Look } from './demo-room.tsx';
import { ROOMS, formOfScreen, roomsOfScreen } from './form-of-screen.ts';

const VIEWERS = ['host', 'guest', 'observer', 'alone'] as const;
const PARTS = ['players', 'rules', 'chat'] as const;
const EIGHT = 8;
const SIXTEEN = 16;
/** Ways, parts, rules, map and foot: fewer are seen nowhere. */
const FEWEST = 7;
const PHONE = { high: 412, input: 'touch', name: 'pixel10', wide: 924 } as const;

/** The names that are seen on the map. */
const platesIn = (room: Element): readonly Element[] =>
  [...room.querySelectorAll(`[data-words="shown"] > span:last-child`)].filter(
    (plate) =>
      plate.textContent !== '' &&
      plate.closest('button')?.parentElement?.closest('div')?.querySelector('img, svg') !== null &&
      plate.checkVisibility(),
  );

/** Words that end in an ellipsis. Names that people wrote may: of a player, and of the room, which is whole in its tip. */
const cutIn = (room: Element): readonly string[] =>
  [...room.querySelectorAll('span, h1, h2, p')]
    .filter(
      (words) =>
        words.closest('ul, [title]') === null &&
        words.scrollWidth > words.clientWidth + PIXEL &&
        getComputedStyle(words).textOverflow === 'ellipsis',
    )
    .map((words) => words.textContent);

const show = async ({ high, input, wide }: Screen, look: Partial<Look>): Promise<Element> => {
  await page.viewport(wide, high);
  const form = formOfScreen(wide, high);
  Object.assign(document.documentElement.dataset, { input, motion: 'reduced', space: ROOMS[form].space });
  const place = document.createElement('div');
  document.body.replaceChildren(place);
  const room = h(HeldRoom, {
    faction: 'uef',
    form,
    places: EIGHT,
    rooms: roomsOfScreen(wide, high),
    situation: 'filled',
    viewer: 'host',
    ...look,
  });
  render(h('div', { class: stage['screen'] }, room), place);
  await document.fonts.ready;
  const frame = place.querySelector('main');
  if (frame === null) {
    throw new TypeError('the room is not there');
  }
  return frame;
};

const screen = (): Box => ({ bottom: innerHeight, left: 0, right: innerWidth, top: 0 });

const offScreen = (pieces: readonly Element[]): readonly string[] =>
  pieces.filter((piece) => !isWithin(seenOf(piece), screen())).map((piece) => nameOf(piece));

/** Those past an edge that no list scrolls to. */
const lostIn = (pieces: readonly Element[]): readonly string[] =>
  pieces
    .filter((piece) => piece.closest('ul') === null && !isWithin(boxOf(piece), screen()))
    .map((piece) => nameOf(piece));

const pictureIn = (room: Element): Element => {
  const picture = room.querySelector('img');
  if (picture === null) {
    throw new TypeError('the map has no picture');
  }
  return picture;
};

const LOOKS = VIEWERS.flatMap((viewer) =>
  [EIGHT, SIXTEEN].flatMap((places) => PARTS.map((part): Partial<Look> => ({ part, places, viewer }))),
);

describe.each(SCREENS)('the room on $name, $wide x $high', (glass) => {
  it.each(LOOKS)('covers nothing and runs over no edge: $viewer, $places places, $part', async (look) => {
    expect.hasAssertions();

    const room = await show(glass, look);
    const pieces = piecesIn(room);

    expect(pieces.length).toBeGreaterThan(FEWEST);
    expect(coveringIn(pieces)).toStrictEqual([]);
    expect(offScreen(pieces)).toStrictEqual([]);
    expect(lostIn(pieces)).toStrictEqual([]);
    expect(writtenOverIn(wordsIn(room))).toStrictEqual([]);
  });

  it('shows the whole map as a square', async () => {
    expect.hasAssertions();

    const room = await show(glass, {});
    const picture = pictureIn(room);
    const { bottom, left, right, top } = boxOf(picture);

    expect(Math.abs(right - left - (bottom - top))).toBeLessThan(PIXEL);
    expect(lostIn([picture])).toStrictEqual([]);
  });

  it.each([EIGHT, SIXTEEN])('lets no name on the map cover another, and cuts no word: %i places', async (places) => {
    expect.hasAssertions();

    const room = await show(glass, { places });

    expect(coveringIn(platesIn(room))).toStrictEqual([]);
    expect(cutIn(room)).toStrictEqual([]);
  });
});

/** How much of the glass the camera of the drawn phone takes at the side that it lies at. */
const CAMERA = 58;

const TURNED = PARTS.flatMap((part) => [
  { left: CAMERA, part, right: 0, side: 'left' },
  { left: 0, part, right: CAMERA, side: 'right' },
]);

const behindCamera = (pieces: readonly Element[], free: Box): readonly string[] =>
  pieces
    .filter((piece) => !isWithin(piece.closest('ul') === null ? boxOf(piece) : seenOf(piece), free))
    .map((piece) => nameOf(piece));

const groundOf = (room: Element): Element => {
  const ground = room.firstElementChild;
  if (ground === null) {
    throw new TypeError('the room has no ground');
  }
  return ground;
};

describe('a phone with a camera in its glass', () => {
  it.each(TURNED)('keeps its controls clear of it while its ground runs on: $side, $part', async (turned) => {
    expect.hasAssertions();

    const { left, part, right } = turned;
    onTestFinished(async () => {
      await cdp().send('Emulation.setSafeAreaInsetsOverride', { insets: {} });
    });
    await cdp().send('Emulation.setSafeAreaInsetsOverride', { insets: { left, right } });
    const room = await show(PHONE, { part });
    const free = { ...screen(), left, right: innerWidth - right };
    const pieces = [pictureIn(room), ...piecesIn(room)];

    expect(behindCamera(pieces, free)).toStrictEqual([]);
    expect(boxOf(groundOf(room))).toStrictEqual(screen());
  });
});

const NAME = `.${head['name'] ?? ''}`;
const roomFor = (words: Element | null): number => (words?.clientWidth ?? Number.NaN) + PIXEL;

describe('the name of the room', () => {
  it.each(SCREENS.filter(({ high, wide }) => !['flat', 'tall'].includes(formOfScreen(wide, high))))(
    'keeps its room before all that is less: $name, $wide x $high',
    async (glass) => {
      expect.hasAssertions();

      const room = await show(glass, {});
      const title = room.querySelector(NAME);

      expect(title?.scrollWidth).toBeLessThanOrEqual(roomFor(title));
    },
  );
});
