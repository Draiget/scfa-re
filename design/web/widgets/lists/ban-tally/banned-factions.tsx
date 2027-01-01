// BannedFactions: the factions that are banned as a whole.
import { h } from 'preact';
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { FACTION_KEYS } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { FACTIONS, FACTION_NAMES } from '#parts/foundations/bans/names.ts';
import { BannedChoice } from './banned-choice.tsx';
import { TallyLine } from './tally-line.tsx';
import { TallyPart } from './tally-part.tsx';

interface Given {
  readonly choices: Choices;
  readonly onBan: (key: string) => void;
}

const BannedFactions = ({ choices, onBan }: Given): JSX.Element | undefined => {
  const whole = FACTIONS.flatMap((faction, at): readonly JSX.Element[] => {
    const ban = FACTION_KEYS[at] ?? '';
    return choices.includes(ban)
      ? [h(BannedChoice, { ban, faction, key: faction, onBan, word: FACTION_NAMES[at] ?? '' })]
      : [];
  });
  return whole.length === 0 ? undefined : (
    <TallyPart name={texts['restrictions/factions']}>
      <TallyLine name={texts['restrictions/whole']}>{whole}</TallyLine>
    </TallyPart>
  );
};

export { BannedFactions };
