// Presets: the rooms that were kept with all their rules, and what can be done with the one in use.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/presets.ts';
import type { PresetsProperties } from '#generated/widgets/dialogs/presets.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { PresetRow } from './row.tsx';
import type { KeptPreset } from './row.tsx';
import styles from './presets.module.css';

interface Around extends Omit<PresetsProperties, 'onChoose'> {
  /** Called with the name of the preset that was pressed, so whoever placed the window takes it into use. */
  readonly onChoose: (name: string) => void;
  /** The kept presets, in their order. */
  readonly presets: readonly KeptPreset[];
}

const Presets = ({
  changed = first.changed,
  inUse,
  onClose,
  onChoose,
  onDuplicate,
  onRemove,
  onRename,
  onSave,
  onSaveAs,
  presets,
}: Around): JSX.Element => {
  const hasInUse = presets.some((preset) => preset.name === inUse);
  const foot = useMemo(
    () => (
      <>
        <Button
          disabled={!changed || !hasInUse}
          label={texts['actions/save']}
          sign="save"
          size="small"
          onActivate={onSave}
        />
        <Button label={texts['presets/save-as-new']} sign="add" size="small" onActivate={onSaveAs} />
        <Button disabled={!hasInUse} label={texts['save-preset/rename']} size="small" onActivate={onRename} />
        <Button disabled={!hasInUse} label={texts['presets/duplicate']} size="small" onActivate={onDuplicate} />
        <Button
          disabled={!hasInUse}
          kind="leave"
          label={texts['load-game/delete']}
          size="small"
          onActivate={onRemove}
        />
      </>
    ),
    [changed, hasInUse, onDuplicate, onRemove, onRename, onSave, onSaveAs],
  );
  return (
    <Window
      className={styles['frame']}
      cancel={texts['menu-games/cancel']}
      foot={foot}
      onClose={onClose}
      title={texts['presets/title']}
    >
      <div class={styles['list']}>
        {presets.map((preset) => (
          <PresetRow inUse={preset.name === inUse} key={preset.name} onChoose={onChoose} preset={preset} />
        ))}
      </div>
    </Window>
  );
};

export { Presets };
export type { KeptPreset } from './row.tsx';
