// PresetWords: the name of the preset in use, and over it what it is and whether it was changed.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import styles from './preset-button.module.css';

interface Around {
  readonly changed: boolean;
  readonly name: string | undefined;
}

const PresetWords = ({ changed, name }: Around): JSX.Element => (
  <span class={styles['words']}>
    {name !== undefined && (
      <span class={styles['note']}>
        {texts['presets/in-use']}
        {changed && <span class={styles['changed']}>{texts['presets/changed']}</span>}
      </span>
    )}
    <span class={styles['name']}>{name ?? texts['presets/title']}</span>
  </span>
);

export { PresetWords };
