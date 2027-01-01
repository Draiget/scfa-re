// WayLine: one way to play of HomeConsole. The first way is the main one.
import type { ComponentProps, JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { icons } from '#generated/foundations/icons.ts';
import { ModeLine } from '#parts/components/navigation/mode-line/mode-line.tsx';
import styles from './home-console.module.css';

type Sign = keyof (typeof icons)['action'];

interface Around {
  readonly label: string;
  readonly main: boolean;
  readonly note?: string | undefined;
  /** Called with the way that was chosen, so whoever placed the console shows it. */
  readonly onChoose: (value: string) => void;
  readonly order: NonNullable<ComponentProps<typeof ModeLine>['order']>;
  readonly sign: Sign;
  readonly value: string;
}

const WayLine = ({ label, main, note, onChoose, order, sign, value }: Around): JSX.Element => {
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <div class={styles['mode']}>
      <ModeLine label={label} main={main} note={note} onActivate={choose} order={order} sign={sign} />
    </div>
  );
};

export { WayLine };
export type { Sign };
