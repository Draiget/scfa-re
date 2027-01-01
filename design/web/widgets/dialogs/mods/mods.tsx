// Mods: every mod by kind on a page over the room, what the shown one does, and switching it on and off there.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/mods.ts';
import type { ModsProperties } from '#generated/widgets/dialogs/mods.ts';
import { texts } from '#generated/foundations/values.ts';
import { FullPage } from '#parts/components/overlays/full-page/full-page.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { ModBody } from './body.tsx';
import { ModTools } from './tools.tsx';
import type { ModLine } from './row.tsx';

interface Around extends Omit<ModsProperties, 'onChoose' | 'onKind' | 'onToggle'> {
  /** The name of the mod that is shown. */
  readonly chosen: string;
  /** Called with the name of the mod that was pressed, so whoever placed the page shows it. */
  readonly onChoose: (name: string) => void;
  /** Called with the name of the mod whose tick was pressed, so whoever placed the page switches it. */
  readonly onToggle: (name: string) => void;
  /** Called with the kind that was chosen, so whoever placed the page shows only those mods. */
  readonly onKind: (value: string) => void;
  /** It has gone back to the room: whoever placed the page takes it away. */
  readonly onLeft: () => void;
  /** The kind that is shown: all, on, or the words of a kind. */
  readonly kind: string;
  /** The mods, in their order. */
  readonly mods: readonly ModLine[];
}

const matches = (mod: ModLine, kind: string): boolean => kind === 'all' || (kind === 'on' ? mod.on : mod.kind === kind);

const Mods = (given: Around): JSX.Element => {
  const { chosen, kind, mods, onAllOff, onChoose, onClose, onKind, onLeft, onToggle, still } = given;
  const { form = first.form, leaving = first.leaving } = given;
  const shown = useMemo(() => mods.filter((mod) => matches(mod, kind)), [kind, mods]);
  const detailed = mods.find((mod) => mod.name === chosen) ?? shown[0];
  const tools = useMemo(
    () => <ModTools anyOn={mods.some((mod) => mod.on)} kind={kind} onAllOff={onAllOff} onKind={onKind} still={still} />,
    [kind, mods, onAllOff, onKind, still],
  );
  return (
    <FullPage
      leaving={leaving}
      low={form === 'flat'}
      note={filled(texts['mods/mods-switched-on'], { count: mods.filter((mod) => mod.on).length })}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['rules/mods']}
      tools={tools}
    >
      <ModBody form={form} detailed={detailed} onChoose={onChoose} onToggle={onToggle} shown={shown} />
    </FullPage>
  );
};

export { Mods };
export type { ModLine } from './row.tsx';
