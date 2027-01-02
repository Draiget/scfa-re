// DressOption: one look of the menu, by the sign of its faction. In the line it stands alone; over the page its name stands beside it.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import type { FactionSignProperties } from '#generated/primitives/graphics/faction-sign.ts';
import { texts } from '#generated/foundations/values.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './dress-picker.module.css';

type Faction = Exclude<FactionSignProperties['faction'], undefined>;

interface Around {
  readonly chosen: boolean;
  readonly faction: Faction;
  readonly kind: string;
  /** Called with the faction whose look was chosen, so whoever placed the picker dresses the menu in it. */
  readonly onChoose: (faction: Faction) => void;
}

const DressOption = ({ chosen, faction, kind, onChoose }: Around): JSX.Element => {
  const name = texts[`factions/${faction}`];
  const label = filled(texts['menu/look'], { faction: name });
  const marks = useMemo(() => ({ 'aria-pressed': String(chosen) }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(faction);
  }, [faction, onChoose]);
  return (
    <Pressable
      class={`${styles['option'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      label={label}
      lit={chosen}
      marks={marks}
      onActivate={choose}
      tip={label}
    >
      <span class={styles['sign']}>
        <FactionSign faction={faction} />
      </span>
      {kind === 'grid' && (
        <span class={styles['name']} title={name}>
          {name}
        </span>
      )}
    </Pressable>
  );
};

export { DressOption };
export type { Faction };
