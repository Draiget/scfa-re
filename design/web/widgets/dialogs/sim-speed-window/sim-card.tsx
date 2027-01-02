// The card: the bars and what the numbers mean. While this computer is measured the step stands over them, and they keep
// Their room unseen, so that nothing moves.
import type { JSX } from 'preact';
import type { SimSpeedWindowProperties } from '#generated/widgets/dialogs/sim-speed-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { SimSpeed } from '#parts/components/status/sim-speed/sim-speed.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './sim-speed-window.module.css';

/** Signed against normal speed, as the room says it: +0 is normal, below it everybody waits. */
const signed = (value: number): string => (value < 0 ? `−${String(-value)}` : `+${String(value)}`);

type Given = Pick<
  SimSpeedWindowProperties,
  'falls' | 'measuring' | 'slowest' | 'slowestName' | 'slowestSpeed' | 'speed' | 'step' | 'tests' | 'usual'
>;

const SimCard = (given: Given): JSX.Element => {
  const { falls, measuring = false, slowest, slowestName, slowestSpeed, speed, step, tests, usual } = given;
  const behind =
    falls > 0
      ? filled(texts['speeds/falls-behind'], { slow: falls, tests })
      : filled(texts['speeds/keeps-up'], { tests });
  return (
    <div class={styles['card']} data-measuring={measuring || undefined}>
      {measuring && <p class={styles['measuring']}>{filled(texts['speeds/measuring-step'], { step: step ?? 1 })}</p>}
      <div class={styles['big']}>
        <SimSpeed speed={speed} />
        <span class={styles['behind']} title={behind}>
          {behind}
        </span>
      </div>
      <p class={styles['about']}>
        {filled(texts['speeds/sim-about'], { slowest: signed(slowest), usual: signed(usual) })}
      </p>
      {slowestName !== undefined && slowestSpeed !== undefined && (
        <p class={styles['about']}>
          {filled(texts['speeds/slowest-line'], { name: slowestName, speed: texts[`speeds/${slowestSpeed}`] })}
        </p>
      )}
    </div>
  );
};

export { SimCard };
