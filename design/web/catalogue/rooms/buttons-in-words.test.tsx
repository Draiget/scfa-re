// Every button of the room and of a skirmish says in words what it does, on every screen: a sign stands alone only where all know it.
import { describe, expect, it } from 'vitest';
import { SCREENS } from '#testing/listed-screens.ts';
import { signsAloneIn } from '#testing/signs-alone.ts';
import { roomOn } from './shown-room.ts';

describe.each(['host', 'guest', 'alone'] as const)('the buttons of the room for a player who is %s', (viewer) => {
  it.each(SCREENS)('have words on $name', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);

    expect(signsAloneIn(show({ viewer }))).toStrictEqual([]);
  });

  it.each(SCREENS)('have words on $name in a room with as many places as a map can have', async (screen) => {
    expect.hasAssertions();

    const show = await roomOn(screen);

    expect(signsAloneIn(show({ places: 16, viewer }))).toStrictEqual([]);
  });
});
