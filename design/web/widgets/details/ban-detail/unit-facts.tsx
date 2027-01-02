// UnitFacts: what a unit costs and can do, in numbers. A value that it does not have is left out.
import type { JSX } from 'preact';
import { Fragment } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import type { UnitLine } from '#parts/foundations/bans/bans.ts';
import styles from './ban-detail.module.css';

/** In the order of the values of a unit. */
const CAPTIONS = [
  texts['units/fact-mass'],
  texts['units/fact-energy'],
  texts['units/fact-health'],
  texts['units/fact-shield'],
  texts['units/fact-speed'],
  texts['units/fact-range'],
] as const;

/** Three digits at a time, with a space between them. */
const spaced = (value: number): string => String(value).replaceAll(/\B(?=(?:\d{3})+(?!\d))/gu, ' ');

const UnitFacts = ({ stats }: Pick<UnitLine, 'stats'>): JSX.Element => (
  <dl class={styles['facts']}>
    {CAPTIONS.map((caption, index) => {
      const value = stats[index] ?? 0;
      return (
        value !== 0 && (
          <Fragment key={caption}>
            <dt class={styles['caption']}>{caption}</dt>
            <dd class={styles['value']}>{spaced(value)}</dd>
          </Fragment>
        )
      );
    })}
  </dl>
);

export { UnitFacts };
