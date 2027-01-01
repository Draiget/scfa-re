// The present setup of this room under a new name; a name that a kept preset already has takes its place.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { PRESETS_DEMO } from '#catalogue/rooms/demo-presets.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SavePreset } from '#parts/widgets/dialogs/save-preset/save-preset.tsx';

interface Around {
  readonly onClose: () => void;
  readonly onSubmit: (name: string) => void;
}

const SavePresetInRoom = (given: Around): JSX.Element => {
  const { onClose, onSubmit } = given;
  const [name, setName] = useState('New preset');
  const submit = useCallback((): void => {
    onSubmit(name.trim());
  }, [name, onSubmit]);
  const taken = PRESETS_DEMO.some((preset) => preset.name === name.trim());
  return (
    <SavePreset
      map={texts['samples/map']}
      name={name}
      onClose={onClose}
      onName={setName}
      onSubmit={submit}
      players={8}
      taken={taken}
    />
  );
};

export { SavePresetInRoom };
