// What follows from a game: its map, how many are in, how good they are, and whether the player at this computer fits.
import { DEMO_MAP, MAPS } from '#catalogue/rooms/demo-maps.ts';
import type { DemoMap } from '#catalogue/rooms/demo-maps.ts';
import type { OpenGame, Seated } from './open-games.ts';

const MY_RATING = 1240;
const TEN = 10;
const THOUSAND = 1000;
const WHOLE = 100;
const DIGITS = 3;

const mapOfGame = ({ map }: Pick<OpenGame, 'map'>): DemoMap => MAPS.get(map) ?? DEMO_MAP;

const sumOf = (players: readonly Seated[]): number => players.reduce((sum, { rating }) => sum + rating, 0);

const meanOf = ({ seated }: Pick<OpenGame, 'seated'>): number =>
  Math.round(sumOf(seated) / Math.max(seated.length, 1) / TEN) * TEN;

const isFull = (game: Pick<OpenGame, 'map' | 'seated'>): boolean => game.seated.length >= mapOfGame(game).places.length;

const isFit = ({ range }: Pick<OpenGame, 'range'>): boolean =>
  range === undefined || (MY_RATING >= range.from && MY_RATING <= range.to);

const teamOf = ({ seated }: Pick<OpenGame, 'seated'>, which: Seated['team']): readonly Seated[] =>
  seated.filter(({ team }) => team === which);

/** How even the two teams are, in percent. Without two teams there is nothing to tell. */
const evenOf = (game: Pick<OpenGame, 'seated'>): number | undefined => {
  const [one, two] = [sumOf(teamOf(game, 1)), sumOf(teamOf(game, 2))];
  return one === 0 || two === 0 ? undefined : Math.round((Math.min(one, two) / Math.max(one, two)) * WHOLE);
};

/** A rating as it is written: 1 310. */
const written = (rating: number): string =>
  rating < THOUSAND
    ? String(rating)
    : `${String(Math.floor(rating / THOUSAND))} ${String(rating % THOUSAND).padStart(DIGITS, '0')}`;

/** What is asked of a player, in words. */
const askedOf = ({ range }: Pick<OpenGame, 'range'>, any: string): string =>
  range === undefined ? any : `${written(range.from)} – ${written(range.to)}`;

export { askedOf, evenOf, isFit, isFull, mapOfGame, meanOf, teamOf, written };
