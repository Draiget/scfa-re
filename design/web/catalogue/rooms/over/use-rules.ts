// What the host of the preview's room sets by its three rows of rules. It stays when another player looks at the room.
import { useMemo } from 'preact/hooks';
import { bansOf } from '#parts/foundations/bans/bans.ts';
import { CATALOGUE_DEMO } from '#catalogue/rooms/demo-units.ts';
import { useBans } from './use-bans.ts';
import type { BansOfRoom } from './use-bans.ts';
import { useMods } from './use-mods.ts';
import type { ModsOfRoom } from './use-mods.ts';
import { useOptions } from './use-options.ts';
import type { Options } from './use-options.ts';

/** How many mods are in use, and how many units may not be built. */
interface Counts {
  readonly bans: number;
  readonly mods: number;
}

interface RulesOfRoom {
  readonly bans: BansOfRoom;
  readonly counts: Counts;
  readonly mods: ModsOfRoom;
  readonly options: Options;
}

/** `onTouch`: called after the host has set something here. */
const useRules = (onTouch: () => void): RulesOfRoom => {
  const bans = useBans(onTouch);
  const mods = useMods(onTouch);
  const options = useOptions(onTouch);
  const counts = useMemo(
    () => ({ bans: bansOf(CATALOGUE_DEMO, bans.chosen).count, mods: mods.mods.filter((mod) => mod.on).length }),
    [bans.chosen, mods.mods],
  );
  return { bans, counts, mods, options };
};

export { useRules };
export type { Counts, RulesOfRoom };
