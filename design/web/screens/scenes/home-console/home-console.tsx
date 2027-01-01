// HomeConsole: the sign and the commander of the player, and the ways to play under them.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { first } from '#generated/screens/scenes/home-console.ts';
import type { HomeConsoleProperties } from '#generated/screens/scenes/home-console.ts';
import { Plating } from '#parts/primitives/surfaces/plating/plating.tsx';
import { ConsoleHead } from './console-head.tsx';
import styles from './home-console.module.css';
import { WayLine } from './way-line.tsx';
import type { Sign } from './way-line.tsx';

interface Way {
  readonly label: string;
  readonly note?: string | undefined;
  readonly sign: Sign;
  readonly value: string;
}

type Around = Omit<HomeConsoleProperties, 'onChoose'> & {
  /** Called with the way that was chosen, so whoever placed the console shows it. */
  readonly onChoose: (value: string) => void;
  /** The ways to play, in their order. The first one is the main one. */
  readonly ways: readonly Way[];
};

/** The lines come in one after another, in this order. */
const ORDER = ['first', 'second', 'third', 'fourth', 'fifth', 'sixth', 'seventh', 'eighth'] as const;

const HomeConsole = ({ faction, form = first.form, name, onChoose, ways }: Around): JSX.Element => (
  <section aria-label={texts['menu/game-name']} class={styles['frame']} data-form={form}>
    {form === 'wide' && <Plating faction={faction} />}
    {form === 'wide' && <ConsoleHead faction={faction} name={name} />}
    <div class={styles['modes']}>
      {ways.map((way, index) => (
        <WayLine
          order={ORDER[index] ?? 'eighth'}
          key={way.value}
          main={index === 0}
          onChoose={onChoose}
          label={way.label}
          note={way.note}
          sign={way.sign}
          value={way.value}
        />
      ))}
    </div>
  </section>
);

export { HomeConsole };
export type { Way };
