// The buttons of the room's head say in words what they do wherever there is room for them, and its title is whole.
import { describe, expect, it } from 'vitest';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import head from '#parts/widgets/bars/room-head/room-head.module.css';
import { PIXEL, wordsIn } from '#testing/boxes.ts';
import { SCREEN_OF } from '#testing/listed-screens.ts';
import { roomOn } from './shown-room.ts';

/** 1920 x 1080, 1920 x 960, 2560 x 1440, and two televisions. */
const WITH_ROOM = ['1600x900, pointer', '1800x900, pointer', '1280x720, pointer', '1369x720, pointer'];
const WORDS = [texts['actions/invite'], texts['actions/load-game'], texts['presets/sample']];

const headOn = async (name: string, viewer: 'guest' | 'host'): Promise<Element> => {
  const screen = SCREEN_OF.get(name);
  if (screen === undefined) {
    throw new TypeError(`there is no screen ${name}`);
  }
  const show = await roomOn(screen);
  const found = show({ viewer }).querySelector(`.${head['frame'] ?? ''}`);
  if (found === null) {
    throw new TypeError('the room has no head');
  }
  return found;
};

const NAME = `.${head['name'] ?? ''}`;
const nameIn = (shown: Element): readonly Element[] => wordsIn(shown).filter((words) => words.matches(NAME));
const isWhole = (words: Element): boolean => words.scrollWidth - words.clientWidth <= PIXEL;

describe.each(WITH_ROOM)('the head of the room on %s', (name) => {
  it('has the words of every button for the host, and a whole title', async () => {
    expect.hasAssertions();

    const shown = await headOn(name, 'host');
    const seen = wordsIn(shown).map(({ textContent }) => textContent);

    expect(seen).toStrictEqual(expect.arrayContaining(WORDS));
    expect(nameIn(shown).map((words) => isWhole(words))).toStrictEqual([true]);
  });

  it('has the words of Invite for a guest, and a whole title', async () => {
    expect.hasAssertions();

    const shown = await headOn(name, 'guest');

    expect(wordsIn(shown).map(({ textContent }) => textContent)).toContain(texts['actions/invite']);
    expect(nameIn(shown).map((words) => isWhole(words))).toStrictEqual([true]);
  });
});
