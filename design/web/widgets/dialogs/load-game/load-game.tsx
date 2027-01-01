// LoadGame: the kept games, newest first, and the one that is shown with what it holds. A page over the room.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/load-game.ts';
import type { LoadGameProperties } from '#generated/widgets/dialogs/load-game.ts';
import { texts } from '#generated/foundations/values.ts';
import { FullPage } from '#parts/components/overlays/full-page/full-page.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { LoadBody } from './body.tsx';
import type { KeptGame } from './row.tsx';
import styles from './load-game.module.css';

type Around = Omit<LoadGameProperties, 'onChoose'> & {
  /** The name of the kept game that is shown. */
  readonly chosen: string;
  /** Called with the name of the kept game that was pressed, so whoever placed the page shows it. */
  readonly onChoose: (name: string) => void;
  /** It is closing now, and goes back to what opened it. Without it: false. */
  readonly leaving?: boolean;
  /** The closing has run its course: whoever placed the page takes it away. */
  readonly onLeft: () => void;
  /** The kept games, newest first. */
  readonly saves: readonly KeptGame[];
};

const LoadGame = (given: Around): JSX.Element => {
  const { chosen, form = first.form, leaving = false, onChoose, onClose, onLeft, onLoad, onRemove, saves } = given;
  const shown = saves.find((save) => save.name === chosen) ?? saves[0];
  const tools = useMemo(
    () =>
      shown === undefined ? undefined : (
        <p class={styles['toolsNote']} title={texts['load-game/load-note']}>
          {texts['load-game/load-note']}
        </p>
      ),
    [shown],
  );
  return (
    <FullPage
      leaving={leaving}
      low={form === 'flat'}
      note={filled(texts['load-game/saved-count'], { count: saves.length })}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['load-game/title']}
      tools={tools}
    >
      <LoadBody form={form} onChoose={onChoose} onLoad={onLoad} onRemove={onRemove} saves={saves} shown={shown} />
    </FullPage>
  );
};

export { LoadGame };
export type { KeptGame } from './row.tsx';
