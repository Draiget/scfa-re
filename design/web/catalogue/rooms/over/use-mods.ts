// The mods of the room of the preview, as its host switches them on and off on their page.
import { useCallback, useState } from 'preact/hooks';
import type { ModLine } from '#parts/widgets/dialogs/mods/mods.tsx';
import { MODS_DEMO } from '#catalogue/rooms/demo-mods.ts';

interface ModsOfRoom {
  /** The name of the mod that is told whole. */
  readonly chosen: string;
  readonly kind: string;
  readonly mods: readonly ModLine[];
  readonly onAllOff: () => void;
  readonly onChoose: (name: string) => void;
  readonly onKind: (kind: string) => void;
  readonly onToggle: (name: string) => void;
}

const useMods = (onTouch: () => void): ModsOfRoom => {
  const [mods, setMods] = useState<readonly ModLine[]>(MODS_DEMO);
  const [kind, onKind] = useState('all');
  const [chosen, onChoose] = useState(MODS_DEMO[0]?.name ?? '');
  const onToggle = useCallback(
    (name: string): void => {
      setMods((before) => before.map((mod) => (mod.name === name ? { ...mod, on: !mod.on } : mod)));
      onTouch();
    },
    [onTouch],
  );
  const onAllOff = useCallback((): void => {
    setMods((before) => before.map((mod) => (mod.on ? { ...mod, on: false } : mod)));
    onTouch();
  }, [onTouch]);
  return { chosen, kind, mods, onAllOff, onChoose, onKind, onToggle };
};

export { useMods };
export type { ModsOfRoom };
