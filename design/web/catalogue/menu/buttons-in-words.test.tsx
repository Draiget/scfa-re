// Every button of the menu and of its list of games says in words what it does, on every screen: a sign stands alone only where
// All know it.
import { describe, expect, it } from 'vitest';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { NOTICES } from './corners/words-of-corners.ts';
import { SCREENS } from '#testing/listed-screens.ts';
import { signsAloneIn } from '#testing/signs-alone.ts';
import { shown } from './shown-menu.ts';

/** The sign of the game leads to its first page, as in every program; More carries the number of the notices; and each faction
 * of the console stands for itself, as it does in a list of players. */
const KNOWN = [
  texts['menu/main-menu'],
  `${texts['actions/more']}. ${filled(texts['menu/new-notifications'], { count: NOTICES.length })}`,
  ...(['uef', 'aeon', 'cybran', 'seraphim'] as const).map((faction) =>
    filled(texts['menu/look'], { faction: texts[`factions/${faction}`] }),
  ),
];

describe.each([undefined, 'games', 'chat', 'saves', 'news'])('the buttons of the menu with %s open', (opens) => {
  it.each(SCREENS)('have words on $name', async (screen) => {
    expect.hasAssertions();

    const place = await shown(screen, opens, true);

    expect(signsAloneIn(place, KNOWN)).toStrictEqual([]);
  });
});
