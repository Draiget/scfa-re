// MenuFoot: the link and its state, the players online, the look of the menu and watching the battle.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/bars/menu-foot.ts';
import type { MenuFootProperties } from '#generated/widgets/bars/menu-foot.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { DressButton } from './dress-button.tsx';
import type { Faction } from './dress-button.tsx';
import styles from './menu-foot.module.css';

type Around = Omit<MenuFootProperties, 'onDress'> & {
  /** Called with the faction whose look was chosen, so whoever placed the line dresses the menu in it. */
  readonly onDress: (faction: Faction) => void;
};

const FACTIONS: readonly Faction[] = ['uef', 'aeon', 'cybran', 'seraphim'];

const MenuFoot = (given: Around): JSX.Element => {
  const { dress, link = first.link, onDress, onServer, onWatch, online, server, watching = first.watching } = given;
  const marks = useMemo(() => ({ 'data-link': link }), [link]);
  const templates = {
    connected: texts['menu/link-connected'],
    connecting: texts['menu/link-connecting'],
    failed: texts['menu/link-failed'],
  } as const;
  const linkWords = link === 'signed-out' ? texts['menu/not-signed-in'] : filled(templates[link], { server });
  const onlineWords = online === undefined ? '' : filled(texts['menu/players-online'], { online });
  return (
    <footer class={styles['frame']}>
      <Pressable class={styles['link']} label={linkWords} marks={marks} onActivate={onServer}>
        <span aria-hidden="true" class={styles['dot']} />
        <span class={styles['link-words']} title={linkWords}>
          {linkWords}
        </span>
      </Pressable>
      <span class={styles['online']} title={onlineWords === '' ? undefined : onlineWords}>
        {onlineWords}
      </span>
      <span class={styles['grow']} />
      <fieldset aria-label={texts['menu/look-of-menu']} class={styles['dress']}>
        {FACTIONS.map((faction) => (
          <DressButton chosen={faction === dress} faction={faction} key={faction} onChoose={onDress} />
        ))}
      </fieldset>
      <span class={styles['watch-slot']}>
        {watching && (
          <Button kind="quiet" label={texts['menu/watch-battle']} onActivate={onWatch} sign="watch" size="small" />
        )}
      </span>
    </footer>
  );
};

export { MenuFoot };
