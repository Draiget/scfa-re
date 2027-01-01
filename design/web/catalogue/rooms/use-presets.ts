// The presets of the room of the preview: which one is in use, and what its host does with them.
import { useCallback, useMemo } from 'preact/hooks';
import { ofMap } from './demo-presets.ts';
import type { DemoPreset } from './demo-presets.ts';
import { placesFor, rowOf } from './demo-players.ts';
import type { Seats } from './demo-players.ts';
import type { ModsOfRoom } from './over/use-mods.ts';
import { mapOf } from './over/shown-maps.ts';
import type { Roster, RosterAction } from './roster-seats.ts';

interface Given extends Pick<Seats, 'situation' | 'viewer'> {
  readonly act: (action: RosterAction) => void;
  /** The map that the room has now, by its name among the maps. */
  readonly map: string;
  readonly mods: ModsOfRoom['mods'];
  readonly roster: Roster;
}

type State = Roster['presets'];

interface PresetsOfRoom extends State {
  readonly onChoose: (name: string) => void;
  readonly onDuplicate: () => void;
  readonly onRemove: () => void;
  readonly onRename: (name: string) => void;
  readonly onSave: () => void;
  readonly onSaveAs: (name: string) => void;
  /** What saving keeps now: the map, and how many players there are. */
  readonly setup: { readonly map: string; readonly players: number };
}

const NO_MODS = 'no mods';

const modsIn = (mods: ModsOfRoom['mods']): string => {
  const used = mods.filter(({ on }) => on).map(({ name }) => name);
  return used.length === 0 ? NO_MODS : used.join(', ');
};

const usePresets = ({ act, map, mods, roster, situation, viewer }: Given): PresetsOfRoom => {
  const { presets, seats } = roster;
  const { kept } = presets;
  const keeps = useMemo((): Omit<DemoPreset, 'name'> => ({ ...ofMap(map), mods: modsIn(mods) }), [map, mods]);
  const onChoose = useCallback(
    (name: string): void => {
      const chosen = kept.find((preset) => preset.name === name);
      if (chosen !== undefined) {
        const rows = placesFor({ places: chosen.places, situation, viewer }).map((row) => rowOf(row));
        act({ kind: 'preset', map, name, seats: rows, to: chosen.mapId });
      }
    },
    [act, kept, map, situation, viewer],
  );
  const onDuplicate = useCallback((): void => {
    act({ kind: 'duplicate-preset' });
  }, [act]);
  const onRemove = useCallback((): void => {
    act({ kind: 'delete-preset' });
  }, [act]);
  const onRename = useCallback(
    (name: string): void => {
      act({ kind: 'rename-preset', name });
    },
    [act],
  );
  const onSave = useCallback((): void => {
    act({ kind: 'save-preset', setup: keeps });
  }, [act, keeps]);
  const onSaveAs = useCallback(
    (name: string): void => {
      act({ kind: 'save-preset-as', preset: { ...keeps, name } });
    },
    [act, keeps],
  );
  const setup = useMemo(
    () => ({ map: mapOf(map).name, players: seats.filter(({ kind }) => kind === 'taken').length }),
    [map, seats],
  );
  return { ...presets, onChoose, onDuplicate, onRemove, onRename, onSave, onSaveAs, setup };
};

export { usePresets };
export type { PresetsOfRoom };
