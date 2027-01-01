// UnitAbout: what a unit is and costs, and what bans it.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { UnitTile } from '#parts/components/data-display/unit-tile/unit-tile.tsx';
import { Tag } from '#parts/components/status/tag/tag.tsx';
import type { Bans, Catalogue, UnitLine } from '#parts/foundations/bans/bans.ts';
import { presetsOn } from '#parts/foundations/bans/choices.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { FACTION_NAMES, factionOf } from '#parts/foundations/bans/names.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { DetailTitle } from './detail-title.tsx';
import { UnitFacts } from './unit-facts.tsx';
import styles from './ban-detail.module.css';

interface Given {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  readonly choices: Choices;
  readonly place: number;
  readonly unit: UnitLine;
}

const EXPERIMENTAL = 4;

const tagsOf = ({ faction, tech, upgrade }: UnitLine): readonly string[] => [
  FACTION_NAMES[faction] ?? '',
  ...(tech === EXPERIMENTAL ? [texts['units/experimental']] : []),
  ...(tech > 0 && tech < EXPERIMENTAL ? [filled(texts['units/tech-n'], { level: tech })] : []),
  ...(upgrade ? [texts['units/upgrade']] : []),
];

const meansOf = ({ bans, catalogue, choices, place }: Omit<Given, 'unit'>): string => {
  const names = presetsOn(catalogue, choices, place);
  if (names.length > 0) {
    return filled(texts['restrictions/banned-by'], { names: names.join(', ') });
  }
  return texts[bans.marks[place] === 0 ? 'restrictions/bans-one' : 'restrictions/banned-by-itself'];
};

const UnitAbout = ({ bans, catalogue, choices, place, unit }: Given): JSX.Element => (
  <>
    <DetailTitle name={unit.name} note={unit.name === unit.kind ? (FACTION_NAMES[unit.faction] ?? '') : unit.kind}>
      <UnitTile faction={factionOf(unit)} ground={unit.ground} name={unit.kind} picture={unit.picture} size="big" />
    </DetailTitle>
    <div class={styles['tags']}>
      {tagsOf(unit).map((label) => (
        <Tag key={label} label={label} />
      ))}
    </div>
    <UnitFacts stats={unit.stats} />
    <p class={styles['means']}>{meansOf({ bans, catalogue, choices, place })}</p>
  </>
);

export { UnitAbout };
