// What the computer of a player says: whether it is ready, how long its messages take, how fast it is.
import { texts } from '#generated/foundations/values.ts';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { SimSpeed } from '#parts/components/status/sim-speed/sim-speed.tsx';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import type { Cells } from '#parts/primitives/grids/player-columns/player-columns.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-row.module.css';

const pingOf = ({ link = first.link, ping }: PlayerRowProperties): string => {
  if (link === 'linking') {
    return texts['players/linking'];
  }
  if (link === 'lost') {
    return texts['players/no-link'];
  }
  return ping === undefined ? '' : filled(texts['players/milliseconds'], { ping });
};

/** How this computer is reached, for the tip on the ping. An AI has none, and the player's own has no ping. */
const linkTipOf = (given: PlayerRowProperties): string => {
  const { holder = first.holder, link = first.link, relay = first.relay } = given;
  if (holder !== 'other') {
    return '';
  }
  if (link === 'linking') {
    return texts['lines/link-linking'];
  }
  if (link === 'lost') {
    return texts['lines/link-lost'];
  }
  return relay ? texts['lines/link-relay'] : texts['lines/link-direct'];
};

/** What the computer of a player says. An AI has none. */
const computerIn = (given: PlayerRowProperties): Cells => {
  const { holder = first.holder, onReady, onSpeed, ready = first.ready, room, speed } = given;
  if (holder === 'computer') {
    return {};
  }
  const isOwn = holder === 'own';
  return {
    ping: !isOwn && (
      <span class={styles['ping']} title={linkTipOf(given)}>
        {pingOf(given)}
      </span>
    ),
    ready: <Tick asked={isOwn && !ready} label={texts['players/ready']} on={ready} onToggle={onReady} still={!isOwn} />,
    speed: speed !== undefined && (
      <Pressable
        class={styles['cell']}
        label={`${texts['players/sim-speed']}: ${texts[`speeds/${speed}`]}`}
        onActivate={onSpeed}
        tip={speed === 'carried' ? texts['lines/carried'] : texts['lines/sim-speed']}
      >
        <SimSpeed speed={speed} words={room === 'wide' ? 'shown' : 'spoken'} />
      </Pressable>
    ),
  };
};

export { computerIn };
