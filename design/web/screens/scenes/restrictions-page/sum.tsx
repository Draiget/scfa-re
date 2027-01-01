// The right column: what is banned now, and below it the detail of what is pointed at.
import { h } from 'preact';
import type { ComponentProps, JSX, RefObject } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { BanDetail } from '#parts/widgets/details/ban-detail/ban-detail.tsx';
import { BanTally } from '#parts/widgets/lists/ban-tally/ban-tally.tsx';
import { usePointed } from './use-pointed.ts';
import styles from './restrictions-page.module.css';

interface Given
  extends Omit<ComponentProps<typeof BanDetail>, 'pointed'>,
    Pick<ComponentProps<typeof BanTally>, 'onBan' | 'onUnit'> {
  /** The page on which units and kinds are pointed at. */
  readonly within: Readonly<RefObject<HTMLElement | null>>;
}

const Sum = ({ onBan, onUnit, within, ...detail }: Readonly<Given>): JSX.Element => {
  const { bans, catalogue, choices } = detail;
  const pointed = usePointed(within);
  return (
    <aside class={styles['sum']}>
      <h3 class={styles['cap']}>
        {texts['restrictions/banned-now']}
        <span class={styles['grow']} />
        <span class={styles['count']}>
          {filled(texts['restrictions/count-of'], { banned: bans.count, units: catalogue.units.length })}
        </span>
      </h3>
      {h(BanTally, { bans, catalogue, choices, framed: true, onBan, onUnit })}
      {h(BanDetail, { ...detail, pointed })}
    </aside>
  );
};

export { Sum };
