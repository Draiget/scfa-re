// What a press on the page of loading a game does to the kept games: loading one, and throwing one away.
import type { Roster, RosterAction } from './roster-seats.ts';

type SaveAction = Extract<RosterAction, { readonly kind: 'load-save' | 'delete-save' }>;

/** Loading a kept game, or throwing it away so that the notice can give it back. An older version's game cannot be loaded. */
const savesAction = (state: Roster, action: RosterAction): Roster | undefined => {
  if (action.kind !== 'load-save' && action.kind !== 'delete-save') {
    return undefined;
  }
  const save = (action satisfies SaveAction).name;
  const kept = state.saves.find(({ name }) => name === save);
  if (kept === undefined) {
    return state;
  }
  if (action.kind === 'load-save') {
    return kept.old === true ? state : { ...state, notice: { text: `"${kept.name}" is loaded`, undo: false } };
  }
  return {
    ...state,
    notice: { text: `"${kept.name}" is deleted`, undo: true },
    saves: state.saves.filter(({ name }) => name !== kept.name),
    savesBefore: state.saves,
  };
};

export { savesAction };
