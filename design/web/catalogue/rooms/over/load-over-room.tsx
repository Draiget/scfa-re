// The page of loading a game over the room of the preview: the kept games, newest first. Loading one closes the page.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { LoadGame } from '#parts/widgets/dialogs/load-game/load-game.tsx';
import type { KeptGame } from '#parts/widgets/dialogs/load-game/load-game.tsx';
import type { Form } from '#catalogue/rooms/form-of-screen.ts';
import type { RosterAction } from '#catalogue/rooms/roster-seats.ts';
import type { Way } from './use-over-room.ts';

interface Given extends Way {
  readonly act: (action: RosterAction) => void;
  readonly form: Form;
  readonly saves: readonly KeptGame[];
}

const LoadOverRoom = ({ act, form, leaving, onClose, onLeft, saves }: Given): JSX.Element => {
  const [chosen, setChosen] = useState('');
  const shown = saves.find((save) => save.name === chosen) ?? saves[0];
  const onLoad = useCallback((): void => {
    if (shown !== undefined && shown.old !== true) {
      act({ kind: 'load-save', name: shown.name });
      onClose();
    }
  }, [act, onClose, shown]);
  const onRemove = useCallback((): void => {
    if (shown !== undefined) {
      act({ kind: 'delete-save', name: shown.name });
    }
  }, [act, shown]);
  return (
    <LoadGame
      chosen={chosen}
      form={form === 'flat' || form === 'tall' ? form : 'wide'}
      leaving={leaving}
      onChoose={setChosen}
      onClose={onClose}
      onLeft={onLeft}
      onLoad={onLoad}
      onRemove={onRemove}
      saves={saves}
    />
  );
};

export { LoadOverRoom };
