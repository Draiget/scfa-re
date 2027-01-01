// RoomHead: the word for the room, its title and host, Invite, and what the host keeps, chooses and loads.
import { h } from 'preact';
import type { JSX } from 'preact';
import { first } from '#generated/widgets/bars/room-head.ts';
import type { RoomHeadProperties } from '#generated/widgets/bars/room-head.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { HeadLine } from '#parts/primitives/surfaces/head-line/head-line.tsx';
import { HostTools } from './host-tools.tsx';
import { RoomTitle } from './room-title.tsx';
import styles from './room-head.module.css';

const RoomHead = (given: RoomHeadProperties): JSX.Element => {
  const {
    changed = first.changed,
    kind = first.kind,
    onInvite,
    preset,
    room = first.room,
    still = first.still,
  } = given;
  const isRoom = kind === 'room';
  return (
    <header
      class={styles['frame']}
      data-kind={kind}
      data-room={room}
      data-changed={(changed && preset !== undefined) || undefined}
    >
      <h1 class={styles['word']}>{isRoom ? texts['room/room'] : texts['room/skirmish']}</h1>
      {isRoom ? h(RoomTitle, given) : <div class={styles['title']} />}
      {isRoom && (
        <Button
          kind="quiet"
          label={texts['actions/invite']}
          onActivate={onInvite}
          sign={room === 'narrow' && !still ? undefined : 'player'}
        />
      )}
      {!still && h(HostTools, given)}
      <HeadLine />
    </header>
  );
};

export { RoomHead };
