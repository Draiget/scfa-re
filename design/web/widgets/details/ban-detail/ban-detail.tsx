// BanDetail: what the kind or the unit is that is pointed at, and what a ban of it means.
import type { JSX } from 'preact';
import type { BanDetailProperties } from '#generated/widgets/details/ban-detail.ts';
import { texts } from '#generated/foundations/values.ts';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { PresetAbout } from './preset-about.tsx';
import { UnitAbout } from './unit-about.tsx';
import styles from './ban-detail.module.css';

/** A unit by its place among all units, or a kind by its key. */
type Pointed = { readonly place: number } | { readonly preset: string };

interface Around extends BanDetailProperties {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  /** The keys that are chosen. */
  readonly choices: Choices;
  /** What the page has under the pointer or the focus. Nothing was pointed at yet: it says what to do. */
  readonly pointed: Pointed | undefined;
}

const contentOf = ({ pointed, ...given }: Around): JSX.Element => {
  const { bans, catalogue, choices, faction } = given;
  if (pointed !== undefined && 'preset' in pointed) {
    const preset = catalogue.presets.get(pointed.preset);
    if (preset !== undefined) {
      return <PresetAbout bans={bans} catalogue={catalogue} choices={choices} faction={faction} preset={preset} />;
    }
  }
  if (pointed !== undefined && 'place' in pointed) {
    const { place } = pointed;
    const unit = catalogue.units[place];
    if (unit !== undefined) {
      return <UnitAbout bans={bans} catalogue={catalogue} choices={choices} place={place} unit={unit} />;
    }
  }
  return <p class={styles['empty']}>{texts['restrictions/detail-empty']}</p>;
};

const BanDetail = (given: Around): JSX.Element => <div class={styles['frame']}>{contentOf(given)}</div>;

export { BanDetail };
export type { Pointed };
