// SavePreset: the name for the present setup, or another name for a preset; a taken name is said under the field.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/save-preset.ts';
import type { SavePresetProperties } from '#generated/widgets/dialogs/save-preset.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './save-preset.module.css';

interface Around extends SavePresetProperties {
  /** Called with the name as written, so whoever placed the window can say whether it is taken. */
  readonly onName?: ((text: string) => void) | undefined;
  /** The name as written. With nothing written, the preset cannot be saved. */
  readonly name: string;
}

const SavePreset = ({
  map,
  name,
  onClose,
  onName,
  onSubmit,
  players,
  taken = first.taken,
  was,
}: Around): JSX.Element => {
  const isRenaming = was !== undefined;
  const isUnwritten = name.trim() === '';
  const isRefused = isRenaming && taken;
  let submitLabel: string = texts['actions/save'];
  if (isRenaming) {
    submitLabel = texts['save-preset/rename'];
  } else if (taken) {
    submitLabel = texts['save-preset/replace'];
  }
  const foot = useMemo(
    () => <Button disabled={isUnwritten || isRefused} kind="main" label={submitLabel} lit onActivate={onSubmit} />,
    [isRefused, isUnwritten, onSubmit, submitLabel],
  );
  let note = '';
  if (taken) {
    note = isRenaming ? texts['save-preset/name-taken-rename'] : texts['save-preset/name-taken-save'];
  }
  return (
    <Window
      cancel={texts['menu-games/cancel']}
      foot={foot}
      onClose={onClose}
      sentence={
        isRenaming ? texts['save-preset/rename-note'] : filled(texts['save-preset/save-preset-keeps'], { map, players })
      }
      title={isRenaming ? texts['save-preset/rename-preset-title'] : texts['save-preset/save-preset-title']}
    >
      <Field
        hint={texts['save-preset/preset-name-hint']}
        label={texts['save-preset/preset-name-hint']}
        onChange={onName}
        value={name}
        wrong={isRefused}
      />
      <p
        class={`${styles['taken'] ?? ''}${isRenaming ? ` ${styles['renaming'] ?? ''}` : ''}`}
        role={isRefused ? 'alert' : undefined}
        title={note}
      >
        {note}
      </p>
    </Window>
  );
};

export { SavePreset };
