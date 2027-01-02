// GamesEmpty: that no game fits, in the place of the list, and the way to show every game again.
import type { JSX } from 'preact';
import type { GamesEmptyProperties } from '#generated/widgets/lists/games-empty.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './games-empty.module.css';

const GamesEmpty = ({ onAll, text }: GamesEmptyProperties): JSX.Element => {
  const words = text ?? texts['menu/no-game-fits'];
  return (
    <div class={styles['frame']}>
      <span class={styles['text']} title={words}>
        {words}
      </span>
      <Button label={texts['menu/show-all-games']} onActivate={onAll} size="small" />
    </div>
  );
};

export { GamesEmpty };
