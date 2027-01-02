// PresetButton: the preset in use, or the way to the list of presets.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/actions/preset-button.ts';
import type { PresetButtonProperties } from '#generated/components/actions/preset-button.ts';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { PresetWords } from './preset-words.tsx';
import styles from './preset-button.module.css';

const PresetButton = ({
  changed = first.changed,
  lit = first.lit,
  name,
  onChoose,
}: PresetButtonProperties): JSX.Element => {
  const isChanged = changed && name !== undefined;
  const marks = useMemo(() => ({ 'data-changed': isChanged || undefined }), [isChanged]);
  const title = name === undefined ? texts['presets/title'] : filled(texts['presets/in-use-named'], { name });
  const label = isChanged ? `${title}, ${texts['presets/changed']}` : title;
  return (
    <Pressable
      class={name === undefined ? styles['frame'] : `${styles['frame'] ?? ''} ${styles['has'] ?? ''}`}
      label={label}
      lit={lit}
      marks={marks}
      onActivate={onChoose}
      tip={name === undefined ? texts['presets/about'] : label}
    >
      <Drawing class={styles['sign']} drawn={name === undefined ? icons.action.add : icons.action.star} />
      <PresetWords changed={isChanged} name={name} />
    </Pressable>
  );
};

export { PresetButton };
