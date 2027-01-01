// FillWindow: a chosen AI on every open place.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { FillWindowProperties } from '#generated/widgets/dialogs/fill-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import styles from './fill-window.module.css';

type Around = Omit<FillWindowProperties, 'onFill'> & {
  /** The AIs that can be put on the open places, in their order. */
  readonly ais: readonly string[];
  /** Called with the name of the AI, so whoever placed the window puts it on every open place. */
  readonly onFill: (name: string) => void;
};

const FillWindow = ({ ais, onClose, onFill }: Around): JSX.Element => {
  const choices = useMemo(() => ais.map((name) => ({ label: name, value: name })), [ais]);
  return (
    <Window kind="beside" onClose={onClose} title={texts['players/fill']}>
      <div class={styles['list']}>
        <ChoiceList choices={choices} label={texts['players/fill']} onChoose={onFill} width="pairs" />
      </div>
    </Window>
  );
};

export { FillWindow };
