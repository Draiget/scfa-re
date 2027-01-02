// AiList: the AIs that can be put in a place, by name. It stands alone in the panel, so that it is as high as its names.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import styles from './seat-panel.module.css';

interface AiListProperties {
  readonly ais: readonly string[];
  readonly name?: string | undefined;
  readonly onChoose: (name: string) => void;
}

const AiList = ({ ais, name, onChoose }: AiListProperties): JSX.Element => {
  const choices = useMemo(() => ais.map((one) => ({ chosen: one === name, label: one, value: one })), [ais, name]);
  return (
    <div class={styles['ais']}>
      <ChoiceList choices={choices} label={texts['places/ai']} onChoose={onChoose} width="pairs" />
    </div>
  );
};

export { AiList };
