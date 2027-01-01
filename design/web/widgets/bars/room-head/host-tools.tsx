// What the host does with the room as a whole.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/bars/room-head.ts';
import type { RoomHeadProperties } from '#generated/widgets/bars/room-head.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { PresetButton } from '#parts/components/actions/preset-button/preset-button.tsx';
import styles from './room-head.module.css';

type Asked = Omit<RoomHeadProperties, 'onAbout' | 'onInvite'>;

const HostTools = ({
  changed = first.changed,
  onLoad,
  onPresets,
  onSave,
  preset,
  presetOpen = first.presetOpen,
  room = first.room,
}: Asked): JSX.Element => (
  <div class={styles['tools']}>
    <span class={styles['save']}>
      <Button
        disabled={!changed || preset === undefined}
        label={texts['actions/save']}
        onActivate={onSave}
        sign="save"
      />
    </span>
    <span class={styles['preset']}>
      <PresetButton changed={changed} lit={presetOpen} name={preset} onChoose={onPresets} />
    </span>
    {room !== 'narrow' && <Button kind="quiet" label={texts['actions/load-game']} onActivate={onLoad} sign="load" />}
  </div>
);

export { HostTools };
