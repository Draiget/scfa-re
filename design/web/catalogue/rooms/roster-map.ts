// What another map does to the roster: each of its places is there, and who has none on it is gone.
import { openSeat, ownOf } from './roster-seats.ts';
import type { Roster } from './roster-seats.ts';

const onMap = (state: Roster, places: number): Roster => {
  const left = state.seats.slice(0, places);
  const added = Array.from({ length: Math.max(0, places - left.length) }, (_none, index) =>
    openSeat(left.length + index + 1),
  );
  const gone = state.seats.slice(places).filter(({ kind }) => kind === 'taken').length;
  const next: Roster = { ...state, before: undefined, left: undefined, notice: undefined, seats: [...left, ...added] };
  return {
    ...next,
    ...(gone > 0 && { notice: { text: `${String(gone)} players have no place on this map`, undo: false } }),
    watching: state.watching || ownOf(next) === undefined,
  };
};

export { onMap };
