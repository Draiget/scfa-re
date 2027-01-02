// PresetFace: what stands for a ban of many units: the sign of a whole faction, or the costliest unit that it takes away.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { UnitTile } from '#parts/components/data-display/unit-tile/unit-tile.tsx';
import { FACTION_KEYS } from '#parts/foundations/bans/bans.ts';
import type { Catalogue } from '#parts/foundations/bans/bans.ts';
import { FACTIONS, faceOf, factionOf } from '#parts/foundations/bans/names.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import styles from './ban-detail.module.css';

interface Given {
  readonly catalogue: Catalogue;
  /** The own faction, whose unit stands for the kind. */
  readonly faction: Faction;
  /** The key of the ban. */
  readonly preset: string;
}

const PresetFace = ({ catalogue, faction, preset }: Given): JSX.Element => {
  const whole = FACTIONS[FACTION_KEYS.indexOf(preset)];
  const face = useMemo(() => faceOf(catalogue, preset, faction), [catalogue, faction, preset]);
  return (
    <span class={styles['face']}>
      {whole !== undefined && <FactionSign faction={whole} />}
      {whole === undefined && face !== undefined && (
        <UnitTile faction={factionOf(face)} ground={face.ground} name={face.kind} picture={face.picture} size="big" />
      )}
    </span>
  );
};

export { PresetFace };
