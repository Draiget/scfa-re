// Rows: the background, the two rails and the ticks, in the order they stand.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import type { Choice } from '#parts/components/selection/choice-list/choice-item.tsx';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import styles from './room-look.module.css';

/** The size of the chat text, from the least to the most the room shows. */
const TEXT_LEAST = 12;
const TEXT_MOST = 22;
/** How many snowflakes fall, from none to the most. */
const SNOW_LEAST = 0;
const SNOW_MOST = 100;

/** The words of one background, by its name. */
const BACK_WORDS: Readonly<Record<string, string>> = {
  'concept-art': texts['room/back-concept'],
  faction: texts['places/faction'],
  map: texts['room/back-map'],
  none: texts['games/none'],
  screenshots: texts['room/back-screenshots'],
};

/** The backgrounds behind the room, in their order. */
const BACKS: readonly string[] = ['map', 'faction', 'concept-art', 'screenshots', 'none'];

/** What of a dragging is asked for. */
interface Written {
  readonly currentTarget: { readonly value: string };
}

interface Around {
  /** What stands behind the room, by its name. */
  readonly back: string;
  /** Names stand in the colours of the players. */
  readonly names: boolean;
  /** Called with the background chosen. */
  readonly onBack: (value: string) => void;
  /** Called with the size of the chat text chosen. */
  readonly onChatText: (value: number) => void;
  /** Called when names in the colours of the players are asked for, or taken back. */
  readonly onNames: () => void;
  /** Called with the number of snowflakes chosen. */
  readonly onSnowflakes: (value: number) => void;
  /** Called when the background filling the screen is asked for, or taken back. */
  readonly onStretch: () => void;
  /** Called when the room in a window is asked for, or taken back. */
  readonly onWindow: () => void;
  /** How many snowflakes fall. */
  readonly snow: number;
  /** The background fills the screen. */
  readonly stretch: boolean;
  /** The size of the chat text. */
  readonly textSize: number;
  /** The room stands in a window. */
  readonly inWindow: boolean;
}

const Rows = ({
  back,
  inWindow,
  names,
  onBack,
  onChatText,
  onNames,
  onSnowflakes,
  onStretch,
  onWindow,
  snow,
  stretch,
  textSize,
}: Around): JSX.Element => {
  const choices = useMemo(
    (): readonly Choice[] =>
      BACKS.map((value) => ({ chosen: value === back, label: BACK_WORDS[value] ?? value, value })),
    [back],
  );
  const writeText = useCallback(
    ({ currentTarget }: Written): void => {
      onChatText(Number(currentTarget.value));
    },
    [onChatText],
  );
  const writeSnow = useCallback(
    ({ currentTarget }: Written): void => {
      onSnowflakes(Number(currentTarget.value));
    },
    [onSnowflakes],
  );
  return (
    <>
      <span class={styles['group']}>
        <span class={styles['caption']} title={texts['room/background']}>
          {texts['room/background']}
        </span>
        <ChoiceList choices={choices} label={texts['room/background']} onChoose={onBack} />
      </span>
      <span class={styles['slider-row']}>
        <span class={styles['caption']} title={texts['room/chat-text']}>
          {texts['room/chat-text']}
        </span>
        <input
          aria-label={texts['room/chat-text']}
          class={styles['slider']}
          max={TEXT_MOST}
          min={TEXT_LEAST}
          onInput={writeText}
          type="range"
          value={textSize}
        />
        <span class={styles['value']} title={String(textSize)}>
          {textSize}
        </span>
      </span>
      <span class={styles['slider-row']}>
        <span class={styles['caption']} title={texts['room/snowflakes']}>
          {texts['room/snowflakes']}
        </span>
        <input
          aria-label={texts['room/snowflakes']}
          class={styles['slider']}
          max={SNOW_MOST}
          min={SNOW_LEAST}
          onInput={writeSnow}
          type="range"
          value={snow}
        />
        <span class={styles['value']} title={String(snow)}>
          {snow}
        </span>
      </span>
      <span class={styles['cell']}>
        <Tick label={texts['room/names-colours']} on={names} onToggle={onNames} />
        <span class={styles['words']} title={texts['room/names-colours']}>
          {texts['room/names-colours']}
        </span>
      </span>
      <span class={styles['cell']}>
        <Tick label={texts['room/fill-screen']} on={stretch} onToggle={onStretch} />
        <span class={styles['words']} title={texts['room/fill-screen']}>
          {texts['room/fill-screen']}
        </span>
      </span>
      <span class={styles['cell']}>
        <Tick label={texts['room/room-in-window']} on={inWindow} onToggle={onWindow} />
        <span class={styles['words']} title={texts['room/room-in-window']}>
          {texts['room/room-in-window']}
        </span>
      </span>
    </>
  );
};

export { Rows };
