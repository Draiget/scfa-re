// The foot of the menu in the preview.
import type { ComponentProps, JSX } from 'preact';
import { MenuFoot } from '#parts/widgets/bars/menu-foot/menu-foot.tsx';
import { dressMenu } from '#catalogue/go-to.ts';
import type { Corners } from './corners/use-corners.ts';

interface Around extends Required<Pick<ComponentProps<typeof MenuFoot>, 'onWatch' | 'watching'>> {
  readonly corners: Corners;
  readonly faction: ComponentProps<typeof MenuFoot>['dress'];
}

const ONLINE = 1284;

const DemoFoot = ({ corners: { link, onServer, server }, faction, onWatch, watching }: Around): JSX.Element => (
  <MenuFoot
    dress={faction}
    link={link}
    onDress={dressMenu}
    onServer={onServer}
    onWatch={onWatch}
    online={link === 'connected' ? ONLINE : undefined}
    server={server}
    watching={watching}
  />
);

export { DemoFoot };
