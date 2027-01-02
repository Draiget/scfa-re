// PresetAbout: what a ban of many units takes away: its name, its sense, the units, and what a click on it does.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import type { Bans, Catalogue, PresetBan } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import type { Faction } from '#parts/foundations/bans/names.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { DetailTitle } from './detail-title.tsx';
import { PresetFace } from './preset-face.tsx';
import { PresetStrip } from './preset-strip.tsx';
import styles from './ban-detail.module.css';

interface Given {
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  readonly choices: Choices;
  readonly faction: Faction;
  readonly preset: PresetBan;
}

const meansOf = ({ bans, choices, preset }: Pick<Given, 'bans' | 'choices' | 'preset'>): string => {
  if (choices.includes(preset.key)) {
    return texts['restrictions/preset-is-on'];
  }
  const more = preset.bans.filter((place) => bans.marks[place] === 0).length;
  return more === 0 ? texts['restrictions/bans-all-already'] : filled(texts['restrictions/bans-more'], { more });
};

const PresetAbout = ({ bans, catalogue, choices, faction, preset }: Given): JSX.Element => (
  <>
    <DetailTitle
      name={preset.name}
      note={filled(texts['restrictions/preset-units-line'], { units: preset.bans.length })}
    >
      <PresetFace catalogue={catalogue} faction={faction} preset={preset.key} />
    </DetailTitle>
    <p class={styles['help']}>{`${preset.help}.`}</p>
    <PresetStrip bans={bans} catalogue={catalogue} places={preset.bans} />
    <p class={styles['means']}>{meansOf({ bans, choices, preset })}</p>
  </>
);

export { PresetAbout };
