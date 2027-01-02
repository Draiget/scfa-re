// MenuBell: the button of the notices, lit and with their number while something is new.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './menu-bar.module.css';

interface Around {
  /** How many notices are new. None: the button carries no number. */
  readonly notices: number;
  readonly onBell: () => void;
}

const MenuBell = ({ notices, onBell }: Around): JSX.Element => (
  <span class={styles['bell']}>
    <Button
      count={notices > 0 ? notices : undefined}
      kind="quiet"
      label={texts['menu/notifications']}
      lit={notices > 0}
      onActivate={onBell}
    />
  </span>
);

export { MenuBell };
