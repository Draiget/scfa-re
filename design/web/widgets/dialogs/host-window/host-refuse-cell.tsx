// HostRefuseCell: whether a player outside the rating stays out, tick and sentence in one cell.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import styles from './host-window.module.css';

interface Around {
  /** Players outside the rating range are refused. */
  readonly enforce: boolean;
  /** Called when the tick is pressed, so whoever placed the window turns it. */
  readonly onEnforce: () => void;
}

const HostRefuseCell = ({ enforce, onEnforce }: Around): JSX.Element => {
  const refuse = texts['menu-games/refuse-outside'];
  return (
    <span class={styles['cell']}>
      <Tick label={refuse} on={enforce} onToggle={onEnforce} />
      <span class={styles['enforce-words']} title={refuse}>
        {refuse}
      </span>
    </span>
  );
};

export { HostRefuseCell };
