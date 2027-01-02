// MenuFoot: the link and its state, the players online, the look of the menu and watching the battle.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/bars/menu-foot.ts';
import type { MenuFootProperties } from '#generated/widgets/bars/menu-foot.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { DressChoice } from './dress-choice.tsx';
import type { Faction } from './dress-button.tsx';
import { LinkButton } from './link-button.tsx';
import styles from './menu-foot.module.css';

type Around = Omit<MenuFootProperties, 'onDress'> & {
  /** Called with the faction whose look was chosen, so whoever placed the line dresses the menu in it. */
  readonly onDress: (faction: Faction) => void;
};

const MenuFoot = (given: Around): JSX.Element => {
  const { dress, link = first.link, onDress, onServer, onWatch, online, server, watching = first.watching } = given;
  const onlineWords = online === undefined ? '' : filled(texts['menu/players-online'], { online });
  const watch = watching && (
    <Button kind="quiet" label={texts['menu/watch-battle']} onActivate={onWatch} sign="watch" size="small" />
  );
  return (
    <footer class={styles['frame']}>
      <div class={styles['line']}>
        <LinkButton link={link} onServer={onServer} server={server} />
        <span class={styles['online']} title={onlineWords === '' ? undefined : onlineWords}>
          {onlineWords}
        </span>
        <span class={styles['grow']} />
        <DressChoice dress={dress} onDress={onDress} />
        <span class={styles['watch-slot']}>{watch}</span>
      </div>
    </footer>
  );
};

export { MenuFoot };
