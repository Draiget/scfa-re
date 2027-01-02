// The ways out of the room: leaving it, the main menu, its look, and all that has no button of its own.
import { RoomWays } from '#parts/components/actions/room-ways/room-ways.tsx';
import { h } from 'preact';
import type { JSX } from 'preact';
import { goToMenu } from '#catalogue/go-to.ts';
import type { Show } from './room-panels.tsx';

const ways = (onShow: Show, room: 'middle' | 'narrow' | 'wide'): JSX.Element =>
  h(RoomWays, {
    onHome: goToMenu,
    onLeave: (): void => {
      onShow({ kind: 'leave' });
    },
    onLook: (): void => {
      onShow({ kind: 'look' });
    },
    onMore: (): void => {
      onShow({ kind: 'more' });
    },
    room,
  });

export { ways };
