// The presets of this room: "Last game" in use, and the room changed since it was kept.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { PRESETS_DEMO } from '#catalogue/rooms/demo-presets.ts';
import { Presets } from '#parts/widgets/dialogs/presets/presets.tsx';
import type { KeptPreset } from '#parts/widgets/dialogs/presets/presets.tsx';

interface Around {
  readonly onClose: () => void;
  readonly onSaveAs: () => void;
}

const PresetsInRoom = (given: Around): JSX.Element => {
  const { onClose, onSaveAs } = given;
  const [presets, setPresets] = useState<readonly KeptPreset[]>(PRESETS_DEMO);
  const [inUse, setInUse] = useState('Last game');
  const [changed, setChanged] = useState(true);
  const choose = useCallback((): void => {
    onClose();
  }, [onClose]);
  const duplicate = useCallback((): void => {
    setPresets((before) => {
      const one = before.find((preset) => preset.name === inUse);
      return one === undefined ? before : [...before, { ...one, name: `${one.name}, copy`, own: false }];
    });
  }, [inUse]);
  const remove = useCallback((): void => {
    setPresets((before) => before.filter((preset) => preset.name !== inUse));
    setInUse('');
    setChanged(true);
  }, [inUse]);
  const save = useCallback((): void => {
    setChanged(false);
  }, []);
  return (
    <Presets
      changed={changed}
      inUse={inUse}
      onChoose={choose}
      onClose={onClose}
      onDuplicate={duplicate}
      onRemove={remove}
      onRename={onSaveAs}
      onSave={save}
      onSaveAs={onSaveAs}
      presets={presets}
    />
  );
};

export { PresetsInRoom };
