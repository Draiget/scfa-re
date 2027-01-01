// The page of the unit restrictions over the room of the preview. The room hears of the bans when they are applied.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { Toast } from '#parts/components/feedback/toast/toast.tsx';
import { RestrictionsPage } from '#parts/screens/scenes/restrictions-page/restrictions-page.tsx';
import { CATALOGUE_DEMO } from '#catalogue/rooms/demo-units.ts';
import { useBanDraft } from './use-ban-draft.ts';
import type { BansOfRoom } from './use-bans.ts';
import type { Way } from './use-over-room.ts';

type Page = ComponentProps<typeof RestrictionsPage>;

interface Given extends BansOfRoom, Required<Pick<Page, 'faction' | 'form'>>, Way {}

const UnitsOverRoom = ({ chosen, onApply, onClose, onSets, sets, ...page }: Given): JSX.Element => {
  const { notice, onUndo, ...draft } = useBanDraft(chosen, { onSets, sets });
  const [listed, setListed] = useState(false);
  const { choices } = draft;
  const onGive = useCallback((): void => {
    onApply(choices);
    onClose();
  }, [choices, onApply, onClose]);
  const onList = useCallback((): void => {
    setListed((before) => !before);
  }, []);
  const toast: JSX.Element | undefined =
    notice && h(Toast, { onUndo, text: notice.text, undo: notice.undo !== undefined });
  return h(RestrictionsPage, {
    ...page,
    ...draft,
    catalogue: CATALOGUE_DEMO,
    listed,
    notice: toast,
    onApply: onGive,
    onClose,
    onList,
    sets,
  });
};

export { UnitsOverRoom };
