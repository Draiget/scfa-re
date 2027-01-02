// Actions: what can be done with this player, in one order.
import type { JSX } from 'preact';
import type { PlayerWindowProperties } from '#generated/widgets/dialogs/player-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-window.module.css';

type Given = Pick<
  PlayerWindowProperties,
  | 'bonus'
  | 'measuring'
  | 'mine'
  | 'onBonus'
  | 'onFriend'
  | 'onKick'
  | 'onMeasure'
  | 'onMessage'
  | 'onMoveObservers'
  | 'onReconnect'
  | 'onSwap'
  | 'still'
>;

const PlayerActions = (given: Given): JSX.Element => {
  const {
    bonus,
    measuring = false,
    mine = false,
    onBonus,
    onFriend,
    onKick,
    onMeasure,
    onMessage,
    onMoveObservers,
    onReconnect,
    onSwap,
    still = false,
  } = given;
  const bonusLabel =
    bonus !== undefined && bonus > 0
      ? filled(texts['players/income-bonus-value'], { bonus })
      : texts['players/income-bonus'];
  return (
    <div class={styles['actions']}>
      {!still && <Button label={texts['players/swap-places']} onActivate={onSwap} size="small" />}
      {!still && <Button label={bonusLabel} onActivate={onBonus} size="small" />}
      {mine && (
        <Button
          disabled={measuring}
          label={texts['speeds/measure-again']}
          onActivate={onMeasure}
          sign="again"
          size="small"
        />
      )}
      {!mine && <Button label={texts['players/private-message']} onActivate={onMessage} size="small" />}
      {!mine && <Button label={texts['players/add-friend']} onActivate={onFriend} size="small" />}
      {!mine && !still && <Button label={texts['players/reconnect']} onActivate={onReconnect} size="small" />}
      {!mine && !still && <Button label={texts['players/move-observers']} onActivate={onMoveObservers} size="small" />}
      {!mine && !still && <Button kind="leave" label={texts['players/kick']} onActivate={onKick} size="small" />}
    </div>
  );
};

export { PlayerActions };
