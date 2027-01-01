// BannedUnit: a unit that is banned by itself, to be allowed again by a press.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { UnitTile } from '#parts/components/data-display/unit-tile/unit-tile.tsx';
import type { UnitLine } from '#parts/foundations/bans/bans.ts';
import { factionOf, fullNameOf } from '#parts/foundations/bans/names.ts';
import { filled } from '#parts/foundations/words/words.ts';

interface Given {
  readonly onUnit: (place: number) => void;
  readonly place: number;
  readonly unit: UnitLine;
}

const BannedUnit = ({ onUnit, place, unit }: Given): JSX.Element => (
  <UnitTile
    faction={factionOf(unit)}
    ground={unit.ground}
    label={filled(texts['restrictions/allow-unit-again'], { name: fullNameOf(unit) })}
    name={unit.kind}
    onPress={onUnit}
    picture={unit.picture}
    place={place}
    size="line"
  />
);

export { BannedUnit };
