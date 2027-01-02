// SaveRow: one kept game: the picture of its map, its name and what it holds, pressed as a whole.
import type { JSX, VNode } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Tag } from '#parts/components/status/tag/tag.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './load-game.module.css';

/** A game that was kept, to go on with in a room. */
interface KeptGame {
  /** The name the player gave the game. */
  readonly name: string;
  /** The name of its map. */
  readonly map: string;
  /** Who took part, in words: against AI, with friends, or how many against how many. */
  readonly men: string;
  /** When it was saved, in words. */
  readonly when: string;
  /** How long it was played, in words. */
  readonly long: string;
  /** How large the kept game is, in words. */
  readonly size: string;
  /** Written by an older version of the game: it cannot be loaded. */
  readonly old?: boolean;
  /** Kept by the game itself, not saved by a player. */
  readonly own?: boolean;
  /** The picture of the map. Its place stands where a game has none to show yet. */
  readonly picture?: VNode;
}

interface Around {
  readonly chosen: boolean;
  readonly onChoose: (name: string) => void;
  readonly save: KeptGame;
}

const SaveRow = (given: Around): JSX.Element => {
  const { chosen, onChoose, save } = given;
  const second = `${save.map}, ${save.men}`;
  const third = filled(texts['load-game/played-line'], { long: save.long, when: save.when });
  const marks = useMemo(() => ({ 'aria-pressed': String(chosen) }), [chosen]);
  const choose = useCallback((): void => {
    onChoose(save.name);
  }, [onChoose, save.name]);
  return (
    <Pressable
      class={styles['row']}
      label={`${save.name}, ${second}, ${third}`}
      lit={chosen}
      marks={marks}
      onActivate={choose}
    >
      <span class={styles['picture']}>{save.picture}</span>
      <span class={styles['words']}>
        <span class={styles['name']} title={save.name}>
          {save.name}
        </span>
        <span class={styles['note']} title={second}>
          {second}
        </span>
        <span class={styles['note']} title={third}>
          {third}
        </span>
      </span>
      {save.old === true && <Tag label={texts['load-game/older-version']} warn />}
      {save.old !== true && save.own === true && <Tag label={texts['presets/by-itself']} />}
      {save.old !== true && save.own !== true && <span />}
    </Pressable>
  );
};

export { SaveRow };
export type { KeptGame };
