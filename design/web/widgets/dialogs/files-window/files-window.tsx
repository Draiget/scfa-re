// FilesWindow: what is missing on this computer for the chosen game, one bar for all of it, and how far it is.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { FilesWindowProperties } from '#generated/widgets/dialogs/files-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { ProgressBar } from '#parts/components/status/progress-bar/progress-bar.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { FilesEntry } from './files-entry.tsx';
import type { ToGet } from './to-get.ts';
import styles from './files-window.module.css';

interface Around extends FilesWindowProperties {
  /** What the game gets, in their order. */
  readonly items: readonly ToGet[];
}

const FilesWindow = ({ game, items, onClose, onGet, percent }: Around): JSX.Element => {
  const getting = filled(texts['menu-games/getting'], { percent });
  const isGetting = percent > 0;
  const foot = useMemo(
    () => <Button disabled={isGetting} kind="main" label={texts['menu-games/get-and-join']} lit onActivate={onGet} />,
    [isGetting, onGet],
  );
  return (
    <Window
      className={styles['frame']}
      cancel={texts['menu-games/cancel']}
      foot={foot}
      onClose={onClose}
      sentence={filled(texts['menu-games/to-play'], { game })}
      title={texts['menu-games/missing']}
    >
      <dl class={styles['list']}>
        {items.map((item) => (
          <FilesEntry item={item} key={`${item.kind}-${item.name}`} />
        ))}
      </dl>
      <div class={styles['track']}>
        <ProgressBar label={getting} percent={percent} />
      </div>
      <p class={styles['note']} title={getting}>
        {getting}
      </p>
    </Window>
  );
};

export { FilesWindow };
export type { ToGet } from './to-get.ts';
