// RoomLook: how the room stands behind the game for this player alone, its background and its text.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/room-look.ts';
import type { RoomLookProperties } from '#generated/widgets/dialogs/room-look.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { Rows } from './rows.tsx';
import styles from './room-look.module.css';

/** The version whose notes the button of what is new opens. */
const VERSION = '2026.12';

type Around = Omit<RoomLookProperties, 'onBack' | 'onChatText' | 'onSnowflakes'> & {
  /** What stands behind the room, by its name: map, faction, concept-art, screenshots or none. */
  readonly back: string;
  /** Called with the background chosen, so whoever placed the window sets it. */
  readonly onBack: (value: string) => void;
  /** Called with the size chosen, so whoever placed the window sets it. */
  readonly onChatText: (value: number) => void;
  /** Called with the number of snowflakes chosen, so whoever placed the window sets it. */
  readonly onSnowflakes: (value: number) => void;
};

const RoomLook = (given: Around): JSX.Element => {
  const {
    back,
    names = first.names,
    onBack,
    onChatText,
    onClassic,
    onClose,
    onNames,
    onNews,
    onSnowflakes,
    onStretch,
    onWindow,
    snow,
    stretch = first.stretch,
    textSize,
    window: inWindow = first.window,
  } = given;
  const foot = useMemo(
    () => (
      <>
        <Button label={texts['room/classic-view']} onActivate={onClassic} sign="classic" />
        <Button label={texts['room/what-new']} onActivate={onNews} sign="news" />
      </>
    ),
    [onClassic, onNews],
  );
  return (
    <Window
      cancel={texts['actions/close']}
      foot={foot}
      kind="window"
      note={filled(texts['menu/version'], { version: VERSION })}
      onClose={onClose}
      title={texts['actions/look']}
    >
      <div class={styles['body']}>
        <Rows
          back={back}
          inWindow={inWindow}
          names={names}
          onBack={onBack}
          onChatText={onChatText}
          onNames={onNames}
          onSnowflakes={onSnowflakes}
          onStretch={onStretch}
          onWindow={onWindow}
          snow={snow}
          stretch={stretch}
          textSize={textSize}
        />
      </div>
    </Window>
  );
};

export { RoomLook };
