// MenuAsides: the end of MenuBar before the player: the notices and the seldom needed actions, as far as the bar has room.
import type { JSX } from 'preact';
import { AsideButton } from './aside-button.tsx';
import { MenuBell } from './menu-bell.tsx';
import styles from './menu-bar.module.css';

interface Around {
  /** The aside that is shown now, by its value. Without one, none is lit. */
  readonly aside: string;
  readonly asides: readonly { readonly label: string; readonly value: string }[];
  readonly hasAsides: boolean;
  readonly hasBell: boolean;
  /** How many notices are new. */
  readonly notices: number;
  /** Called with the aside that was chosen, so whoever placed the bar does it. */
  readonly onAside: (value: string) => void;
  readonly onBell: () => void;
}

const MenuAsides = ({ aside, asides, hasAsides, hasBell, notices, onAside, onBell }: Around): JSX.Element => (
  <span class={styles['asides']}>
    {hasBell && <MenuBell notices={notices} onBell={onBell} />}
    {hasAsides &&
      asides.map(({ label, value }) => (
        <AsideButton chosen={value === aside} key={value} label={label} onChoose={onAside} value={value} />
      ))}
  </span>
);

export { MenuAsides };
