// One observer: rating, ping and CPU score under the name.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Avatar } from '#parts/primitives/graphics/avatar/avatar.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './observers-window.module.css';

/** One player who only looks on in the room. */
interface Observer {
  /** The FAF CPU score of the observer, where the room knows it. Without it only the rating stands under the name. */
  readonly cpu?: number | undefined;
  /** This observer is the player at this computer. Without it: another player. */
  readonly me?: boolean;
  readonly name: string;
  /** How long a message to the observer takes, in milliseconds, where the room knows it. */
  readonly ping?: number | undefined;
  readonly rating: number;
}

interface Given {
  /** Called with the name of the observer, so whoever placed the window writes to them alone. */
  readonly onMessage: (name: string) => void;
  /** Called with the name of the observer, so whoever placed the window sends them out of the room. */
  readonly onRemove: (name: string) => void;
  readonly observer: Observer;
  /** The room is this player's own, so an observer can be sent away. */
  readonly own: boolean;
}

const ObserverRow = ({ observer, onMessage, onRemove, own }: Given): JSX.Element => {
  const { cpu, me = false, name, ping, rating } = observer;
  const message = useCallback((): void => {
    onMessage(name);
  }, [name, onMessage]);
  const remove = useCallback((): void => {
    onRemove(name);
  }, [name, onRemove]);
  const note =
    me || ping === undefined || cpu === undefined
      ? filled(texts['people/rating-only'], { rating })
      : filled(texts['people/rating-full'], { cpu, ping, rating });
  const shown = me ? `${name} ${texts['people/you-suffix']}` : name;
  return (
    <div class={styles['entry']}>
      <Avatar name={name} />
      <span class={styles['words']}>
        <span class={styles['name']} title={shown}>
          {shown}
        </span>
        <span class={styles['note']} title={note}>
          {note}
        </span>
      </span>
      {!me && (
        <span class={styles['actions']}>
          <Button kind="quiet" label={texts['people/message']} onActivate={message} size="small" />
          {own && (
            <Button
              kind="quiet"
              label={texts['players/remove']}
              onActivate={remove}
              sign="remove"
              size="small"
              words="spoken"
            />
          )}
        </span>
      )}
    </div>
  );
};

export { ObserverRow };
export type { Observer };
