// MoreButton: opens all that has no button of its own in the bar, with the number of new notices where they stand there too.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './menu-bar.module.css';

interface Around {
  /** How many notices are new. None: the button carries no number. */
  readonly notices: number;
  readonly onMore: () => void;
}

const MOST_SHOWN = 99;

/** More than that is shown as 99+, so that the number never grows over the sign. */
const badgeOf = (notices: number): string => (notices > MOST_SHOWN ? '99+' : String(notices));

/** What is spoken: the number over the sign says nothing by itself. */
const spokenOf = (notices: number): string =>
  notices > 0
    ? `${texts['actions/more']}. ${filled(texts['menu/new-notifications'], { count: notices })}`
    : texts['actions/more'];

const MoreButton = ({ notices, onMore }: Around): JSX.Element => (
  <span class={styles['more']}>
    <Button kind="quiet" label={spokenOf(notices)} onActivate={onMore} sign="more" words="spoken" />
    {notices > 0 && (
      <span aria-hidden="true" class={styles['badge']}>
        {badgeOf(notices)}
      </span>
    )}
  </span>
);

export { MoreButton };
