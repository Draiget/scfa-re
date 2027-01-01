// RoomWays: Leave, and the quiet ways beside it. Where there is no room for their words, one button opens them all.
import type { JSX } from 'preact';
import { first } from '#generated/components/actions/room-ways.ts';
import type { RoomWaysProperties } from '#generated/components/actions/room-ways.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './room-ways.module.css';

const RoomWays = ({ onHome, onLeave, onLook, onMore, room = first.room }: RoomWaysProperties): JSX.Element => {
  const isWide = room === 'wide';
  return (
    <nav class={styles['frame']} data-room={room}>
      <Button label={texts['actions/leave']} onActivate={onLeave} sign={room === 'narrow' ? undefined : 'leave'} />
      {!isWide && <Button kind="quiet" label={texts['actions/more']} onActivate={onMore} sign="more" words="spoken" />}
      {isWide && <Button kind="quiet" label={texts['actions/home']} onActivate={onHome} />}
      {isWide && <Button kind="quiet" label={texts['actions/look']} onActivate={onLook} />}
    </nav>
  );
};

export { RoomWays };
