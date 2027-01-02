// DressButton: one look of the menu in MenuFoot, by the sign of its faction.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './menu-foot.module.css';

type Faction = 'aeon' | 'cybran' | 'seraphim' | 'uef';

interface Around {
  readonly chosen: boolean;
  readonly faction: Faction;
  /** Called with the faction whose look was chosen, so whoever placed the line dresses the menu in it. */
  readonly onChoose: (faction: Faction) => void;
}

const DressButton = ({ chosen, faction, onChoose }: Around): JSX.Element => {
  const label = filled(texts['menu/look'], { faction: texts[`factions/${faction}`] });
  const choose = useCallback((): void => {
    onChoose(faction);
  }, [faction, onChoose]);
  return (
    <Pressable
      class={`${styles['dress-button'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      label={label}
      lit={chosen}
      onActivate={choose}
      tip={label}
    >
      <span class={styles['dress-sign']}>
        <FactionSign faction={faction} />
      </span>
    </Pressable>
  );
};

export { DressButton };
export type { Faction };
