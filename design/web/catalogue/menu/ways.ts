// The ways to play on the first page, and the other parts of the menu, as the bar names them.
import { openSkirmish } from '#catalogue/go-to.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';

const WAYS = [
  { label: texts['menu/custom-games'], note: texts['menu/open-games'], sign: 'globe', value: 'games' },
  { label: texts['samples/matchmaking'], note: texts['samples/match-note'], sign: 'wait', value: 'match' },
  { label: texts['samples/campaign'], note: texts['samples/campaign-note'], sign: 'flag', value: 'campaign' },
  { label: texts['samples/training'], note: texts['samples/training-note'], sign: 'school', value: 'training' },
  { label: texts['samples/skirmish'], note: texts['samples/skirmish-note'], sign: 'ai', value: 'skirmish' },
  { label: texts['samples/load-skirmish'], note: texts['samples/saved-games-note'], sign: 'load', value: 'saves' },
  { label: texts['samples/lan'], note: texts['samples/lan-note'], sign: 'lan', value: 'lan' },
] as const;

const SECTIONS = [
  { label: texts['samples/play'], sign: 'play', value: 'games' },
  { label: texts['players/chat'], sign: 'chat', value: 'chat' },
  { label: texts['samples/leaderboards'], sign: 'trophy', value: 'ranks' },
  { label: texts['samples/replays'], sign: 'film', value: 'replays' },
  { label: texts['samples/vault'], sign: 'box', value: 'vault' },
  { label: texts['samples/units'], sign: 'units', value: 'units' },
] as const;

const ASIDES = [
  { label: texts['menu/news'], sign: 'news', value: 'news' },
  { label: texts['samples/changelog'], sign: 'book', value: 'changelog' },
  { label: texts['samples/report-bug'], sign: 'bug', value: 'bug' },
  { label: texts['samples/settings'], sign: 'cog', value: 'options' },
] as const;

/** The pages of the section that holds the news. */
const NEWS = [
  { label: texts['menu/news'], value: 'news' },
  { label: 'Events', value: 'events' },
  { label: 'Links', value: 'links' },
] as const;

/** The pages that share a section, side by side under the bar. */
const STRIPS = [WAYS, NEWS] as const;

interface Named {
  readonly label: string;
  readonly value: string;
}

/** The pages beside a page. Without any: the page is a section of its own. */
const besides = (page: string): readonly Named[] =>
  STRIPS.find((strip) => strip.some(({ value }) => value === page)) ?? [];

/** What the bar lights for a page: nothing for the first page, else its section. */
const sectionOf = (page: string | undefined): string => (page === undefined ? '' : (besides(page)[0]?.value ?? page));

/** What the player calls each of them. */
const nameOf = (page: string): string =>
  [...WAYS, ...NEWS, ...SECTIONS, ...ASIDES, { label: 'Player profile', value: 'profile' }].find(
    ({ value }) => value === page,
  )?.label ?? '';

/** What the button of a way to play does: a skirmish begins in a room, and every other way opens in the menu itself. */
const wayTo =
  (open: (way: string) => void) =>
  (way: string): void => {
    if (way === 'skirmish') {
      openSkirmish();
    } else {
      open(way);
    }
  };

export { ASIDES, SECTIONS, WAYS, besides, nameOf, sectionOf, wayTo };
