// The roster of the demo room: who has each place, and every change a press in the room makes to it.
// Pure: a press is an action, the reducer answers a new roster. Nothing here knows a window, a screen or a timer.
// One place at a time stands in roster-places.ts. The whole room stands in roster-teams.ts. The places as data stand in roster-seats.ts.
// The kept games stand in roster-saves.ts. The presets stand in roster-presets.ts.
import { placeAction } from './roster-places.ts';
import { savesAction } from './roster-saves.ts';
import { teamsAction } from './roster-teams.ts';
import { presetsAction, withPresets } from './roster-presets.ts';
import { onMap } from './roster-map.ts';
import type { Roster, RosterAction } from './roster-seats.ts';

const changedBy = (state: Roster, action: RosterAction): Roster => {
  if (action.kind === 'undo') {
    return state.before === undefined && state.savesBefore === undefined
      ? state
      : {
          ...state,
          before: undefined,
          left: undefined,
          notice: undefined,
          saves: state.savesBefore ?? state.saves,
          savesBefore: undefined,
          seats: state.before ?? state.seats,
        };
  }
  if (action.kind === 'dismiss-notice') {
    return { ...state, before: undefined, notice: undefined, savesBefore: undefined };
  }
  if (action.kind === 'map') {
    return onMap(state, action.places);
  }
  if (action.kind === 'say') {
    return { ...state, before: undefined, notice: { text: action.text, undo: false }, savesBefore: undefined };
  }
  return (
    placeAction(state, action) ??
    teamsAction(state, action) ??
    savesAction(state, action) ??
    presetsAction(state, action) ??
    state
  );
};

const rosterReducer = (state: Roster, action: RosterAction): Roster =>
  withPresets(state, changedBy(state, action), action);

export { rosterReducer };
export { initialRoster, watcherOf } from './roster-seats.ts';
export type { Roster, RosterAction, Seat } from './roster-seats.ts';
