// SectionTab: one section of MenuBar, with its sign and its name.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './menu-bar.module.css';

type Sign = keyof (typeof icons)['action'];

interface Around {
  readonly chosen: boolean;
  readonly label: string;
  /** Called with the section that was chosen, so whoever placed the bar shows that section. */
  readonly onChoose: (value: string) => void;
  readonly sign: Sign;
  readonly value: string;
}

const SectionTab = ({ chosen, label, onChoose, sign, value }: Around): JSX.Element => {
  const marks = useMemo(() => ({ 'aria-current': chosen ? 'true' : undefined }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <Pressable
      class={`${styles['tab'] ?? ''}${chosen ? ` ${styles['chosen'] ?? ''}` : ''}`}
      label={label}
      marks={marks}
      onActivate={choose}
    >
      <Drawing class={styles['tab-sign']} drawn={icons.action[sign]} />
      <span class={styles['tab-label']} title={label}>
        {label}
      </span>
    </Pressable>
  );
};

export { SectionTab };
