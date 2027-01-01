// BannedChoice: a choice that bans units, to be allowed again by a press.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import type { Faction } from '#parts/foundations/bans/names.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './ban-tally.module.css';

interface Given {
  readonly ban: string;
  /** Given where the choice is a whole faction. */
  readonly faction?: Faction | undefined;
  readonly onBan: (key: string) => void;
  readonly word: string;
}

const BannedChoice = ({ ban, faction, onBan, word }: Given): JSX.Element => {
  const allow = useCallback((): void => {
    onBan(ban);
  }, [ban, onBan]);
  const label = filled(texts['restrictions/allow-unit-again'], { name: word });
  return (
    <Pressable class={styles['choice']} label={label} onActivate={allow} tip={texts['restrictions/allow-again']}>
      {faction !== undefined && (
        <span class={styles['side']}>
          <FactionSign faction={faction} />
        </span>
      )}
      {word}
      <Drawing class={styles['cross']} drawn={icons.action.remove} />
    </Pressable>
  );
};

export { BannedChoice };
