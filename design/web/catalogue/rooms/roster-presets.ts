// The preset in use in the demo room: what puts another in its place, and what marks it as changed since it was kept.
import type { DemoPreset } from './demo-presets.ts';
import { openSeat, remembered } from './roster-seats.ts';
import type { Roster, RosterAction } from './roster-seats.ts';

type Presets = Roster['presets'];
type PresetAction = Extract<RosterAction, { readonly kind: `${string}-preset` }>;

/** What a preset keeps: after one of these the room is no longer as its preset was kept. */
const KEPT_IN_PRESET: ReadonlySet<RosterAction['kind']> = new Set([
  'ai',
  'all-places',
  'balance',
  'close',
  'colour',
  'faction',
  'fill',
  'map',
  'move',
  'move-observers',
  'open-place',
  'remove-ai',
  'swap',
  'take',
  'team',
  'touch',
  'unfill',
]);

const inUseOf = ({ presets: { inUse, kept } }: Roster): DemoPreset | undefined =>
  kept.find(({ name }) => name === inUse);

/** The name of a copy: one that no kept preset has. */
const copyNameOf = (name: string, kept: Presets['kept']): string => {
  const copy = `${name}, copy`;
  return kept.some((preset) => preset.name === copy) ? copyNameOf(copy, kept) : copy;
};

/** The preset with this name takes the place of the one that has it, else it stands last. */
const keptWith = (kept: Presets['kept'], preset: DemoPreset): Presets['kept'] =>
  kept.some(({ name }) => name === preset.name)
    ? kept.map((one) => (one.name === preset.name ? preset : one))
    : [...kept, preset];

const told = (state: Roster, text: string, presets: Presets): Roster => ({
  ...state,
  before: undefined,
  notice: { text, undo: false },
  presets,
  savesBefore: undefined,
});

const isOfPresetInUse = (action: RosterAction): action is PresetAction => action.kind.endsWith('-preset');

/** What is done with the preset in use. */
const inUseAction = (state: Roster, inUse: DemoPreset, action: PresetAction): Roster => {
  const { presets } = state;
  const { kept } = presets;
  if (action.kind === 'delete-preset') {
    return {
      ...remembered(state, state.seats, `"${inUse.name}" is deleted`),
      presets: { changed: true, inUse: undefined, kept: kept.filter((one) => one !== inUse) },
    };
  }
  if (action.kind === 'duplicate-preset') {
    const copy = { ...inUse, name: copyNameOf(inUse.name, kept), own: false };
    return { ...state, presets: { ...presets, kept: [...kept, copy] } };
  }
  if (action.kind === 'rename-preset') {
    const { name } = action;
    return told(state, 'Renamed', {
      ...presets,
      inUse: name,
      kept: kept.map((one) => (one === inUse ? { ...one, name } : one)),
    });
  }
  return told(state, `"${inUse.name}" is saved`, {
    changed: false,
    inUse: inUse.name,
    kept: keptWith(kept, { ...inUse, ...action.setup }),
  });
};

/** Another preset takes the place of the one in use. Whoever only looks on takes no place by it. */
const chosen = (state: Roster, { name, seats }: Extract<RosterAction, { readonly kind: 'preset' }>): Roster => {
  const places = state.watching ? seats.map((seat) => (seat.holder === 'own' ? openSeat(seat.place) : seat)) : seats;
  return {
    ...remembered(state, places, `"${name}" is in use`),
    presets: { ...state.presets, changed: false, inUse: name },
  };
};

/** What a press in the presets does. */
const presetsAction = (state: Roster, action: RosterAction): Roster | undefined => {
  if (action.kind === 'preset') {
    return chosen(state, action);
  }
  if (action.kind === 'save-preset-as') {
    const { preset } = action;
    return told(state, `"${preset.name}" is saved`, {
      changed: false,
      inUse: preset.name,
      kept: keptWith(state.presets.kept, preset),
    });
  }
  if (!isOfPresetInUse(action)) {
    return undefined;
  }
  const inUse = inUseOf(state);
  return inUse === undefined ? state : inUseAction(state, inUse, action);
};

/** What undoing gives back of the presets and the map, as the notice of the last press stands for it. */
const undoneOf = (state: Roster, next: Roster, action: RosterAction): Pick<Roster, 'mapBefore' | 'presetsBefore'> => {
  const { mapBefore, presets, presetsBefore } = state;
  if (next.notice !== state.notice) {
    return {
      mapBefore: action.kind === 'preset' ? action.map : undefined,
      presetsBefore: next.notice?.undo === true ? presets : undefined,
    };
  }
  // The rules are not given back by undoing, so the room stays changed by them.
  return {
    mapBefore,
    presetsBefore: action.kind === 'touch' && presetsBefore ? { ...presetsBefore, changed: true } : presetsBefore,
  };
};

/** The roster after a press, with the preset marked as changed where the press changed what it keeps. */
const withPresets = (state: Roster, next: Roster, action: RosterAction): Roster => {
  if (action.kind === 'undo') {
    return {
      ...next,
      mapBefore: undefined,
      presets: next === state ? state.presets : (state.presetsBefore ?? state.presets),
      presetsBefore: undefined,
    };
  }
  const isChanged = KEPT_IN_PRESET.has(action.kind) && (action.kind === 'touch' || next !== state);
  return next === state && !isChanged
    ? state
    : {
        ...next,
        ...undoneOf(state, next, action),
        presets: isChanged && !next.presets.changed ? { ...next.presets, changed: true } : next.presets,
      };
};

export { presetsAction, withPresets };
