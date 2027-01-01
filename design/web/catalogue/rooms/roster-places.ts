// What a press on one place does to the roster: taking, changing, shutting, opening, moving, sending away.
// The bulk actions on the whole room stand in roster-teams.ts.
import { aiSeat, at, changed, freeColourOf, openSeat, ownOf, ownSeat, ratingOfAi, seatAt } from './roster-seats.ts';
import type { Roster, RosterAction } from './roster-seats.ts';

type Change = Extract<RosterAction, { readonly kind: 'colour' | 'faction' | 'team' }>;
type Away = Extract<RosterAction, { readonly kind: 'remove-ai' | 'kick' }>;
type Shut = Extract<RosterAction, { readonly kind: 'close' | 'open-place' }>;

const takePlace = (state: Roster, place: number): Roster => {
  const own = ownOf(state);
  if (seatAt(state, place)?.kind !== 'open') {
    return state;
  }
  const seated = own ?? ownSeat(freeColourOf(state.seats), place);
  const seats = state.seats.map((one) => {
    if (one.place === place) {
      return { ...seated, place };
    }
    return own !== undefined && one.place === own.place ? openSeat(one.place) : one;
  });
  return { ...state, left: undefined, seats, watching: false };
};

const changePlace = (state: Roster, action: Change): Roster => {
  switch (action.kind) {
    case 'colour': {
      const used = state.seats.some(
        ({ colour, kind, place }) => kind === 'taken' && place !== action.place && colour === action.colour,
      );
      return used ? state : changed(state, action.place, (seat) => ({ ...seat, colour: action.colour }));
    }
    case 'faction': {
      return changed(state, action.place, (seat) => ({ ...seat, faction: action.faction }));
    }
    case 'team': {
      return changed(state, action.place, (seat) => ({ ...seat, team: action.team }));
    }
    default: {
      return state;
    }
  }
};

const aiPlace = (state: Roster, action: Extract<RosterAction, { readonly kind: 'ai' }>): Roster => {
  const seat = seatAt(state, action.place);
  if (seat?.kind === 'open') {
    const ai = aiSeat({
      colour: freeColourOf(state.seats),
      filled: false,
      name: action.name,
      place: action.place,
      team: (action.place % 2) + 1,
    });
    return at(state, action.place, ai);
  }
  return changed(state, action.place, (one) =>
    one.holder === 'computer' ? { ...one, name: action.name, rating: ratingOfAi(action.name) } : undefined,
  );
};

const awayPlace = (state: Roster, action: Away): Roster => {
  const seat = seatAt(state, action.place);
  if (action.kind === 'remove-ai') {
    if (seat?.kind !== 'taken' || seat.holder !== 'computer') {
      return state;
    }
    const seats = state.seats.map((one) => (one.place === action.place ? openSeat(one.place) : one));
    return { ...state, before: state.seats, notice: { text: `${seat.name ?? ''} was removed`, undo: true }, seats };
  }
  if (seat?.kind !== 'taken' || seat.holder !== 'other' || seat.name === undefined) {
    return state;
  }
  return {
    ...at(state, action.place, openSeat(action.place)),
    before: undefined,
    lines: [...state.lines, `${seat.name} was removed from the room`],
    notice: { text: `${seat.name} was removed`, undo: false },
  };
};

const shutPlace = (state: Roster, action: Shut): Roster => {
  const seat = seatAt(state, action.place);
  if (action.kind === 'close') {
    return seat?.kind === 'open'
      ? at(state, action.place, { kind: 'closed', mex: action.mex, place: action.place })
      : state;
  }
  return seat?.kind === 'closed' ? at(state, action.place, openSeat(action.place)) : state;
};

const movePlace = (state: Roster, action: Extract<RosterAction, { readonly kind: 'move' }>): Roster => {
  const from = seatAt(state, action.from);
  if (from?.kind !== 'taken' || seatAt(state, action.to)?.kind !== 'open') {
    return state;
  }
  const seats = state.seats.map((one) => {
    if (one.place === action.to) {
      return { ...from, place: action.to };
    }
    return one.place === action.from ? openSeat(one.place) : one;
  });
  return { ...state, seats };
};

const swapPlace = (state: Roster, action: Extract<RosterAction, { readonly kind: 'swap' }>): Roster => {
  const first = seatAt(state, action.one);
  const second = seatAt(state, action.two);
  if (first === undefined || second === undefined || first.kind === 'closed' || second.kind === 'closed') {
    return state;
  }
  if (first.kind === 'taken' && second.kind === 'open') {
    return movePlace(state, { from: action.one, kind: 'move', to: action.two });
  }
  if (second.kind === 'taken' && first.kind === 'open') {
    return movePlace(state, { from: action.two, kind: 'move', to: action.one });
  }
  if (first.kind !== 'taken' || second.kind !== 'taken') {
    return state;
  }
  const seats = state.seats.map((one) => {
    if (one.place === action.one) {
      return { ...second, place: action.one };
    }
    return one.place === action.two ? { ...first, place: action.two } : one;
  });
  return { ...state, seats };
};

const observePlace = (state: Roster): Roster => {
  if (!state.watching) {
    const own = ownOf(state);
    if (own === undefined) {
      return { ...state, watching: true };
    }
    return { ...at(state, own.place, openSeat(own.place)), left: { ...own, ready: false }, watching: true };
  }
  const former = state.left === undefined ? undefined : seatAt(state, state.left.place);
  const target = former?.kind === 'open' ? former : state.seats.find(({ kind }) => kind === 'open');
  if (target === undefined) {
    return { ...state, notice: { text: 'No place is open: you get the first one that opens', undo: false } };
  }
  const seated =
    state.left === undefined ? ownSeat(freeColourOf(state.seats), target.place) : { ...state.left, ready: false };
  return { ...at(state, target.place, { ...seated, place: target.place }), left: undefined, watching: false };
};

const readyPlace = (state: Roster): Roster => {
  const own = ownOf(state);
  return own === undefined ? state : at(state, own.place, { ...own, ready: own.ready !== true });
};

const watchPlace = (state: Roster, place: number): Roster => {
  const seat = seatAt(state, place);
  if (seat?.kind !== 'taken' || seat.holder !== 'other' || seat.name === undefined) {
    return state;
  }
  return {
    ...at(state, place, openSeat(place)),
    notice: { text: `${seat.name} watches now`, undo: false },
    observers: [...state.observers, { name: seat.name, ping: seat.ping, rating: seat.rating ?? 0 }],
  };
};

/** The rest of the actions on one place, after the first ones in placeAction. */
const restPlaceAction = (state: Roster, action: RosterAction): Roster | undefined => {
  if (action.kind === 'move') {
    return movePlace(state, action);
  }
  if (action.kind === 'swap') {
    return swapPlace(state, action);
  }
  if (action.kind === 'observe') {
    return observePlace(state);
  }
  if (action.kind === 'ready') {
    return readyPlace(state);
  }
  if (action.kind === 'move-observers') {
    return watchPlace(state, action.place);
  }
  return undefined;
};

/** The roster after an action on one place, or undefined while the action is none of those. */
const placeAction = (state: Roster, action: RosterAction): Roster | undefined => {
  if (action.kind === 'take') {
    return takePlace(state, action.place);
  }
  if (action.kind === 'colour' || action.kind === 'faction' || action.kind === 'team') {
    return changePlace(state, action);
  }
  if (action.kind === 'ai') {
    return aiPlace(state, action);
  }
  if (action.kind === 'remove-ai' || action.kind === 'kick') {
    return awayPlace(state, action);
  }
  if (action.kind === 'close' || action.kind === 'open-place') {
    return shutPlace(state, action);
  }
  return restPlaceAction(state, action);
};

export { placeAction };
