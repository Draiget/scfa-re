// The name for the present setup of this room, or another name for the preset in use.
// A name that a kept preset already has takes its place by saving, and is refused by renaming.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { SavePreset } from '#parts/widgets/dialogs/save-preset/save-preset.tsx';
import type { PresetsOfRoom } from '#catalogue/rooms/use-presets.ts';

interface Around {
  readonly onClose: () => void;
  readonly presets: PresetsOfRoom;
  /** The name that the preset has now, while it is being renamed. */
  readonly was?: string | undefined;
}

const SavePresetInRoom = ({ onClose, presets, was }: Around): JSX.Element => {
  const { kept, onRename, onSaveAs, setup } = presets;
  const [name, setName] = useState(was ?? 'New preset');
  const written = name.trim();
  const submit = useCallback((): void => {
    if (was === undefined) {
      onSaveAs(written);
    } else {
      onRename(written);
    }
    onClose();
  }, [onClose, onRename, onSaveAs, was, written]);
  return (
    <SavePreset
      map={setup.map}
      name={name}
      onClose={onClose}
      onName={setName}
      onSubmit={submit}
      players={setup.players}
      taken={written !== was && kept.some((preset) => preset.name === written)}
      was={was}
    />
  );
};

export { SavePresetInRoom };
