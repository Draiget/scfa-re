// What a press on the whole room does to the roster: filling, balancing, shutting or opening every place.
// Taking the filled AIs away stands here too. One place at a time stands in roster-places.ts.
import { choices } from '#parts/foundations/tokens/tokens.ts';
import { aiSeat, openSeat, ratingOf, remembered } from './roster-seats.ts';
import type { Roster, RosterAction } from './roster-seats.ts';

type Settings = Extract<RosterAction, { readonly kind: 'auto' | 'fill-teams' | 'remove-observer' }>;

const fillRoom = (state: Roster, action: Extract<RosterAction, { readonly kind: 'fill' }>): Roster => {
  const open = state.seats.filter(({ kind }) => kind === 'open');
  if (open.length === 0) {
    return state;
  }
  const used = new Set(state.seats.filter(({ kind }) => kind === 'taken').map(({ colour }) => colour));
  const seats = state.seats.map((seat) => {
    if (seat.kind !== 'open') {
      return seat;
    }
    const colour = choices.player.find((one) => !used.has(one)) ?? 'white';
    used.add(colour);
    return aiSeat({
      colour,
      filled: true,
      name: action.name,
      place: seat.place,
      team: ((seat.place - 1) % state.fillTeams) + 1,
    });
  });
  return remembered(state, seats, `${String(open.length)} x ${action.name} added`);
};

const balanceRoom = (state: Roster): Roster => {
  const ranked = state.seats
    .filter(({ kind }) => kind === 'taken')
    .toSorted((one, other) => ratingOf(other) - ratingOf(one));
  if (ranked.length < 2) {
    return state;
  }
  const half = Math.ceil(ranked.length / 2);
  let sumOne = 0;
  let sumTwo = 0;
  let countOne = 0;
  let countTwo = 0;
  const teams = new Map<number, number>();
  for (const seat of ranked) {
    const rating = ratingOf(seat);
    if (countOne >= half || (countTwo < half && sumTwo < sumOne)) {
      teams.set(seat.place, 2);
      sumTwo += rating;
      countTwo += 1;
    } else {
      teams.set(seat.place, 1);
      sumOne += rating;
      countOne += 1;
    }
  }
  const seats = state.seats.map((seat) =>
    seat.kind === 'taken' ? { ...seat, team: teams.get(seat.place) ?? seat.team } : seat,
  );
  return remembered(state, seats, 'Two teams balanced by rating');
};

const allPlaces = (state: Roster): Roster => {
  const shut = state.seats.some(({ kind }) => kind === 'closed');
  const seats = state.seats.map((seat) => {
    if (shut && seat.kind === 'closed') {
      return openSeat(seat.place);
    }
    return !shut && seat.kind === 'open' ? { kind: 'closed' as const, mex: false, place: seat.place } : seat;
  });
  return seats.every((seat, index) => seat === state.seats[index])
    ? state
    : remembered(state, seats, shut ? 'All places are open' : 'The open places are closed');
};

const unfillRoom = (state: Roster): Roster => {
  const filled = state.seats.filter(({ filled: marker }) => marker === true);
  if (filled.length === 0) {
    return state;
  }
  const seats = state.seats.map((seat) => (seat.filled === true ? openSeat(seat.place) : seat));
  return remembered(state, seats, `${String(filled.length)} AIs removed`);
};

const settingsRoom = (state: Roster, action: Settings): Roster => {
  switch (action.kind) {
    case 'auto': {
      return { ...state, auto: action.value };
    }
    case 'fill-teams': {
      return { ...state, fillTeams: action.value };
    }
    case 'remove-observer': {
      return { ...state, observers: state.observers.filter(({ name }) => name !== action.name) };
    }
    default: {
      return state;
    }
  }
};

/** The roster after an action on the whole room, or undefined while the action is none of those. */
const teamsAction = (state: Roster, action: RosterAction): Roster | undefined => {
  if (action.kind === 'fill') {
    return fillRoom(state, action);
  }
  if (action.kind === 'balance') {
    return balanceRoom(state);
  }
  if (action.kind === 'all-places') {
    return allPlaces(state);
  }
  if (action.kind === 'unfill') {
    return unfillRoom(state);
  }
  if (action.kind === 'auto' || action.kind === 'fill-teams' || action.kind === 'remove-observer') {
    return settingsRoom(state, action);
  }
  return undefined;
};

export { teamsAction };
