// PlayerWindow: one player, and what can be done with them.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/player-window.ts';
import type { PlayerWindowProperties } from '#generated/widgets/dialogs/player-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { FactRow } from '#parts/components/data-display/fact-row/fact-row.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { PlayerActions } from './player-actions.tsx';
import styles from './player-window.module.css';

/** Signed against normal speed, as the room says it: +0 is normal, below it everybody waits. */
const signed = (value: number): string => (value < 0 ? `−${String(-value)}` : `+${String(value)}`);

const PlayerWindow = (given: PlayerWindowProperties): JSX.Element => {
  const {
    cpu,
    deviation,
    games,
    measuring = first.measuring,
    mine = first.mine,
    name,
    bonus,
    onBonus: handleBonus,
    onClose,
    onFriend: handleFriend,
    onKick: handleKick,
    onMeasure: handleMeasure,
    onMessage: handleMessage,
    onMoveObservers: handleMoveObservers,
    onReconnect: handleReconnect,
    onSwap: handleSwap,
    still = first.still,
    ping,
    rating,
    relay = first.relay,
    slowest,
    speed,
    usual,
  } = given;
  const sim =
    measuring && mine
      ? texts['speeds/sim-measuring']
      : filled(texts['speeds/sim-line'], {
          slowest: signed(slowest),
          speed: texts[`speeds/${speed}`],
          usual: signed(usual),
        });
  return (
    <Window kind="beside" onClose={onClose} title={name}>
      <div class={styles['facts']}>
        <FactRow
          caption={texts['players/rating']}
          value={filled(texts['players/rating-value'], { deviation, rating })}
        />
        <FactRow caption={texts['players/games-on-faf']} value={String(games)} />
        {ping !== undefined && (
          <FactRow
            caption={texts['players/ping']}
            value={filled(relay ? texts['players/ping-relay'] : texts['players/ping-direct'], { ping })}
          />
        )}
        <FactRow caption={texts['players/sim-speed']} value={sim} />
        <FactRow caption={texts['speeds/cpu-caption']} value={String(cpu)} />
      </div>
      <PlayerActions
        bonus={bonus}
        measuring={measuring}
        mine={mine}
        onBonus={handleBonus}
        onFriend={handleFriend}
        onKick={handleKick}
        onMeasure={handleMeasure}
        onMessage={handleMessage}
        onMoveObservers={handleMoveObservers}
        onReconnect={handleReconnect}
        onSwap={handleSwap}
        still={still}
      />
    </Window>
  );
};

export { PlayerWindow };
