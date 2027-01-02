// The units that the host of the preview's room has banned, and the sets of bans that he has kept.
import { useCallback, useState } from 'preact/hooks';
import type { ChoiceSet } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { KEPT_DEMO } from '#catalogue/rooms/demo-bans.ts';

interface BansOfRoom {
  /** What the room has banned now. */
  readonly chosen: Choices;
  readonly onApply: (choices: Choices) => void;
  readonly onSets: (sets: readonly ChoiceSet[]) => void;
  readonly sets: readonly ChoiceSet[];
}

const useBans = (onTouch: () => void): BansOfRoom => {
  const [chosen, setChosen] = useState<Choices>([]);
  const [sets, onSets] = useState(KEPT_DEMO);
  const onApply = useCallback(
    (choices: Choices): void => {
      setChosen(choices);
      onTouch();
    },
    [onTouch],
  );
  return { chosen, onApply, onSets, sets };
};

export { useBans };
export type { BansOfRoom };
