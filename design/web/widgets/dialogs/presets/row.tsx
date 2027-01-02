// PresetRow: one kept preset: the picture of its map, its name and what it holds, pressed as a whole.
import type { JSX, VNode } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Tag } from '#parts/components/status/tag/tag.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './presets.module.css';

/** A room kept with all its rules. */
interface KeptPreset {
  /** The name of the preset. */
  readonly name: string;
  /** The name of its map. */
  readonly map: string;
  /** How many places its map has. */
  readonly places: number;
  /** Its mods, in words, or that it has none. */
  readonly mods: string;
  /** Kept by the game itself, not saved by a player. */
  readonly own?: boolean;
  /** The picture of the map. Its place stands where a preset has none to show yet. */
  readonly picture?: VNode;
}

interface Around {
  readonly inUse: boolean;
  readonly onChoose: (name: string) => void;
  readonly preset: KeptPreset;
}

const PresetRow = ({ inUse, onChoose, preset }: Around): JSX.Element => {
  const line = filled(texts['presets/preset-line'], { mods: preset.mods, places: preset.places });
  const marks = useMemo(() => ({ 'aria-pressed': String(inUse) }), [inUse]);
  const choose = useCallback((): void => {
    onChoose(preset.name);
  }, [onChoose, preset.name]);
  return (
    <Pressable
      class={styles['row']}
      label={`${preset.name}, ${preset.map}, ${line}`}
      lit={inUse}
      marks={marks}
      onActivate={choose}
    >
      <span class={styles['picture']}>{preset.picture}</span>
      <span class={styles['words']}>
        <span class={styles['name']} title={preset.name}>
          {preset.name}
        </span>
        <span class={styles['note']} title={preset.map}>
          {preset.map}
        </span>
        <span class={styles['note']} title={line}>
          {line}
        </span>
      </span>
      {inUse && <Tag label={texts['presets/in-use']} />}
      {!inUse && preset.own === true && <Tag label={texts['presets/by-itself']} />}
      {!inUse && preset.own !== true && <span />}
    </Pressable>
  );
};

export { PresetRow };
export type { KeptPreset };
