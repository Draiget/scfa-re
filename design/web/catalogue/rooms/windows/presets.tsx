// The presets of this room, and what is done with the one in use. Choosing one closes them.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Presets } from '#parts/widgets/dialogs/presets/presets.tsx';
import type { Show } from '#catalogue/rooms/room-panels.tsx';
import type { PresetsOfRoom } from '#catalogue/rooms/use-presets.ts';

interface Around {
  readonly onClose: () => void;
  readonly onShow: Show;
  readonly presets: PresetsOfRoom;
}

const PresetsInRoom = ({ onClose, onShow, presets }: Around): JSX.Element => {
  const { changed, inUse, kept, onChoose, onDuplicate, onRemove, onSave } = presets;
  const choose = useCallback(
    (name: string): void => {
      onChoose(name);
      onClose();
    },
    [onChoose, onClose],
  );
  const rename = useCallback((): void => {
    onShow({ kind: 'rename-preset' });
  }, [onShow]);
  const saveAs = useCallback((): void => {
    onShow({ kind: 'save-preset' });
  }, [onShow]);
  return (
    <Presets
      changed={changed}
      inUse={inUse ?? ''}
      onChoose={choose}
      onClose={onClose}
      onDuplicate={onDuplicate}
      onRemove={onRemove}
      onRename={rename}
      onSave={onSave}
      onSaveAs={saveAs}
      presets={kept}
    />
  );
};

export { PresetsInRoom };
