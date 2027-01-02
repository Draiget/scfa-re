// JoiningWindow: linking with the host and the others, or the room that filled before this computer got in.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/joining-window.ts';
import type { JoiningWindowProperties } from '#generated/widgets/dialogs/joining-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { ProgressBar } from '#parts/components/status/progress-bar/progress-bar.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './joining-window.module.css';

const JoiningWindow = ({
  full = first.full,
  game,
  onBack,
  onObserve,
  onStop,
}: JoiningWindowProperties): JSX.Element => {
  const foot = useMemo(
    () => (full ? <Button kind="main" label={texts['players/observe']} lit onActivate={onObserve} /> : undefined),
    [full, onObserve],
  );
  const sentence = full ? filled(texts['menu-games/full-sentence'], { game }) : texts['menu-games/linking'];
  const title = full ? texts['menu-games/full-title'] : filled(texts['menu-games/joining-game'], { game });
  return (
    <Window
      className={styles['frame']}
      cancel={texts[full ? 'menu-games/back' : 'menu-games/stop']}
      foot={foot}
      onClose={full ? onBack : onStop}
      sentence={sentence}
      title={title}
    >
      {!full && (
        <div class={styles['track']}>
          <ProgressBar label={texts['menu-games/linking']} />
        </div>
      )}
    </Window>
  );
};

export { JoiningWindow };
