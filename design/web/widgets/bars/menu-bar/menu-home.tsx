// MenuHome: the sign and the name of the game with its version, the way to the main menu.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './menu-bar.module.css';

interface Around {
  /** The faction whose look the menu carries, and whose sign stands in the bar. */
  readonly faction: 'uef' | 'aeon' | 'cybran' | 'seraphim';
  /** The name of the game. */
  readonly game: string;
  /** Called when the home is pressed, so whoever placed the bar shows the main menu. */
  readonly onHome: () => void;
  /** The version of the game, as it stands under its name. */
  readonly versionLine: string;
}

const MenuHome = ({ faction, game, onHome, versionLine }: Around): JSX.Element => (
  <Pressable class={styles['home']} label={texts['menu/main-menu']} onActivate={onHome} tip={texts['menu/main-menu']}>
    <span class={styles['emblem']}>
      <FactionSign faction={faction} />
    </span>
    <span class={styles['words']}>
      <span class={styles['game']} title={game}>
        {game}
      </span>
      <span class={styles['version']} title={versionLine}>
        {versionLine}
      </span>
    </span>
  </Pressable>
);

export { MenuHome };
