// PlayerCaptions: the names of the columns, on the same grid as the lines below them.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/player-captions.ts';
import type { PlayerCaptionsProperties } from '#generated/components/data-display/player-captions.ts';
import { texts } from '#generated/foundations/values.ts';
import { Icon } from '#parts/primitives/graphics/icon/icon.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { PlayerColumns } from '#parts/primitives/grids/player-columns/player-columns.tsx';
import type { Cells } from '#parts/primitives/grids/player-columns/player-columns.tsx';
import styles from './player-captions.module.css';

const captionsOf = ({ measuring = first.measuring, onLinks, onMeasure, room }: PlayerCaptionsProperties): Cells => ({
  name: <span class={styles['name']}>{texts['players/name']}</span>,
  ping: (
    <Pressable
      class={styles['pressed']}
      label={texts['players/ping']}
      onActivate={onLinks}
      tip={texts['lines/ping-caption']}
    >
      <span>{texts['players/ping']}</span>
    </Pressable>
  ),
  rating: <span title={texts['lines/rating-caption']}>{texts['players/rating']}</span>,
  ready: (
    <span title={texts['players/ready']}>
      {room === 'least' ? <Icon sign="done" size="small" /> : texts['players/ready']}
    </span>
  ),
  speed: (
    <Pressable
      class={styles['pressed']}
      disabled={measuring}
      label={texts['players/sim-speed']}
      onActivate={onMeasure}
      tip={texts['lines/measure']}
    >
      <span>{texts['players/sim-speed']}</span>
      {room !== 'middle' && <Icon sign="again" size="small" />}
    </Pressable>
  ),
  team: <span>{texts['players/team-caption']}</span>,
});

const PlayerCaptions = (given: PlayerCaptionsProperties): JSX.Element => (
  <div class={styles['frame']}>
    <PlayerColumns cells={captionsOf(given)} room={given.room} />
  </div>
);

export { PlayerCaptions };
