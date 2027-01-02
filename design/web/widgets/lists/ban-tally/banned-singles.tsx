// BannedSingles: the units that are banned by themselves, a line for each faction.
import { h } from 'preact';
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { ALONE } from '#parts/foundations/bans/bans.ts';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import { FACTIONS, FACTION_NAMES } from '#parts/foundations/bans/names.ts';
import { BannedUnit } from './banned-unit.tsx';
import { TallyLine } from './tally-line.tsx';
import { TallyPart } from './tally-part.tsx';

interface Given {
  readonly bans: Bans;
  readonly catalogue: Pick<Catalogue, 'units'>;
  readonly onUnit: (place: number) => void;
}

const BannedSingles = ({ bans, catalogue, onUnit }: Given): JSX.Element | undefined => {
  const byFaction = FACTIONS.map((): JSX.Element[] => []);
  for (const [place, mark] of bans.marks.entries()) {
    const unit = catalogue.units[place];
    if (mark === ALONE && unit !== undefined) {
      byFaction[unit.faction]?.push(h(BannedUnit, { key: place, onUnit, place, unit }));
    }
  }
  const lines = byFaction.flatMap((children, at): readonly JSX.Element[] =>
    children.length === 0 ? [] : [h(TallyLine, { children, key: FACTIONS[at], name: FACTION_NAMES[at] ?? '' })],
  );
  return lines.length === 0 ? undefined : <TallyPart name={texts['restrictions/single-units']}>{lines}</TallyPart>;
};

export { BannedSingles };
