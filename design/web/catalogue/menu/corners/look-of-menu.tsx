// The look of the menu: the faction whose armour it wears, or the own one.
import type { ComponentProps, JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { dressMenu } from '#catalogue/go-to.ts';
import { DressPicker } from '#parts/components/selection/dress-picker/dress-picker.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Corners } from './use-corners.ts';

interface Around {
  readonly corners: Corners;
  readonly faction: ComponentProps<typeof DressPicker>['dress'];
}

const LookOfMenu = ({ corners, faction }: Around): JSX.Element => {
  const { onClose } = corners;
  const [isOwn, setOwn] = useState(true);
  const own = useCallback((): void => {
    setOwn((before) => !before);
  }, []);
  return (
    <Window onClose={onClose} title={texts['menu/look-of-menu']}>
      <DressPicker dress={faction} kind="grid" onDress={dressMenu} onOwn={own} own={isOwn} />
    </Window>
  );
};

export { LookOfMenu };
