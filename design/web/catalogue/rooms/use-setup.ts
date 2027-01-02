// How the room of the preview is set up by its host: its rules, its presets, and what the controls of the room say of both.
import { useCallback } from 'preact/hooks';
import type { Seats } from './demo-players.ts';
import { useRules } from './over/use-rules.ts';
import type { RulesOfRoom } from './over/use-rules.ts';
import type { Roster, RosterAction } from './roster-seats.ts';
import { saidOfOptions, spawnOf } from './said.ts';
import type { Said } from './said.ts';
import { usePresets } from './use-presets.ts';
import type { PresetsOfRoom } from './use-presets.ts';

interface Given extends Pick<Seats, 'situation' | 'viewer'> {
  readonly act: (action: RosterAction) => void;
  /** The map that the room has now, by its name among the maps. */
  readonly map: string;
  readonly roster: Roster;
  /** What the controls say instead, where the viewer asks for it. */
  readonly said: Partial<Said> | undefined;
}

interface Setup {
  readonly presets: PresetsOfRoom;
  readonly rules: RulesOfRoom;
  readonly said: Partial<Said>;
}

const useSetup = ({ act, map, roster, said, situation, viewer }: Given): Setup => {
  const onTouch = useCallback((): void => {
    act({ kind: 'touch' });
  }, [act]);
  const rules = useRules(onTouch);
  const presets = usePresets({ act, map, mods: rules.mods.mods, roster, situation, viewer });
  const { options } = rules.options;
  return {
    presets,
    rules,
    said: {
      changed: presets.changed,
      options: saidOfOptions(options),
      preset: presets.inUse,
      spawn: spawnOf(options),
      ...said,
    },
  };
};

export { useSetup };
