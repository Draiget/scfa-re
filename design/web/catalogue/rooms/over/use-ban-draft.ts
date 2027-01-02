// The bans as the player changes them on their page. The room hears of them only when he applies them.
import { useEffect, useMemo, useState } from 'preact/hooks';
import { bansOf } from '#parts/foundations/bans/bans.ts';
import type { Bans, ChoiceSet } from '#parts/foundations/bans/bans.ts';
import { areAllBanned, presetsOn, withKey, withPlaces, withReady, withSet } from '#parts/foundations/bans/choices.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import { ALL } from '#parts/widgets/lists/ban-units/seen.ts';
import type { Filters } from '#parts/widgets/lists/ban-units/seen.ts';
import { CATALOGUE_DEMO } from '#catalogue/rooms/demo-units.ts';

/** How long a notice stands: while it can be taken back, longer. */
const UNDO_MS = 10_000;
const PLAIN_MS = 4000;

interface Notice {
  readonly text: string;
  readonly undo?: () => void;
}

interface Kept {
  readonly onSets: (sets: readonly ChoiceSet[]) => void;
  /** The sets of the player, which the room keeps at once. */
  readonly sets: readonly ChoiceSet[];
}

interface Draft {
  readonly bans: Bans;
  readonly choices: Choices;
  readonly filters: Filters;
  readonly naming: boolean;
  readonly notice: Notice | undefined;
  readonly onAllow: () => void;
  readonly onBan: (key: string) => void;
  readonly onDrop: (set: ChoiceSet) => void;
  readonly onFilter: (changes: Partial<Filters>) => void;
  readonly onGroup: (places: readonly number[]) => void;
  readonly onKeep: (name: string) => void;
  readonly onName: () => void;
  readonly onReady: (set: ChoiceSet) => void;
  readonly onSet: (set: ChoiceSet) => void;
  readonly onUndo: () => void;
  readonly onUnit: (place: number) => void;
  readonly onUnname: () => void;
}

/** A notice that goes by itself. */
const useNotice = (): [Notice | undefined, (notice: Notice | undefined) => void] => {
  const [notice, setNotice] = useState<Notice>();
  useEffect(() => {
    const timer = globalThis.setTimeout(
      () => {
        setNotice(undefined);
      },
      notice?.undo === undefined ? PLAIN_MS : UNDO_MS,
    );
    return (): void => {
      globalThis.clearTimeout(timer);
    };
  }, [notice]);
  return [notice, setNotice];
};

const useBanDraft = (chosen: Choices, { onSets, sets }: Kept): Draft => {
  const [choices, setChoices] = useState(chosen);
  const [notice, setNotice] = useNotice();
  const [filters, setFilters] = useState(ALL);
  const [naming, setNaming] = useState(false);
  const bans = useMemo(() => bansOf(CATALOGUE_DEMO, choices), [choices]);
  return useMemo(() => {
    const onPlaces = (places: readonly number[]): Choices => {
      const after = withPlaces(CATALOGUE_DEMO, choices, places);
      setChoices(after);
      return after;
    };
    return {
      bans,
      choices,
      filters,
      naming,
      notice,
      onAllow: (): void => {
        setChoices([]);
      },
      onBan: (key): void => {
        setChoices(withKey(choices, key));
      },
      onDrop: (set): void => {
        onSets(sets.filter((one) => one !== set));
        setNotice({
          text: filled(texts['ban-sets/set-deleted'], { name: set.name }),
          undo: () => {
            onSets(sets);
          },
        });
      },
      onFilter: (changes): void => {
        setFilters({ ...filters, ...changes });
      },
      onGroup: (places): void => {
        const wasBanned = areAllBanned(bans, places);
        const after = onPlaces(places);
        const { marks } = bansOf(CATALOGUE_DEMO, after);
        if (wasBanned && places.some((place) => marks[place] !== 0)) {
          setNotice({ text: texts['restrictions/some-stay'] });
        }
      },
      onKeep: (name): void => {
        setNaming(false);
        onSets([...sets.filter((one) => one.name !== name), { keys: choices, name }]);
        setNotice({ text: filled(texts['ban-sets/set-saved'], { name }) });
      },
      onName: (): void => {
        setNaming(true);
      },
      onReady: ({ keys }): void => {
        setChoices(withReady(choices, keys));
      },
      onSet: ({ keys }): void => {
        setChoices(withSet(choices, keys));
      },
      onUndo: (): void => {
        notice?.undo?.();
        setNotice(undefined);
      },
      onUnit: (place): void => {
        const names = presetsOn(CATALOGUE_DEMO, choices, place);
        const isAlone = choices.includes(CATALOGUE_DEMO.units[place]?.id ?? '');
        if (names.length > 0 && !isAlone) {
          setNotice({ text: filled(texts['restrictions/preset-bans-it'], { names: names.join(', ') }) });
          return;
        }
        onPlaces([place]);
      },
      onUnname: (): void => {
        setNaming(false);
      },
    };
  }, [bans, choices, filters, naming, notice, onSets, setNotice, sets]);
};

export { useBanDraft };
