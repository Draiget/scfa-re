// LinkButton: the link to the server and its state, in words.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { MenuFootProperties } from '#generated/widgets/bars/menu-foot.ts';
import { texts } from '#generated/foundations/values.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './menu-foot.module.css';

type Around = Pick<MenuFootProperties, 'onServer' | 'server'> & Required<Pick<MenuFootProperties, 'link'>>;

const LinkButton = ({ link, onServer, server }: Around): JSX.Element => {
  const marks = useMemo(() => ({ 'data-link': link }), [link]);
  const templates = {
    connected: texts['menu/link-connected'],
    connecting: texts['menu/link-connecting'],
    failed: texts['menu/link-failed'],
  } as const;
  const words = link === 'signed-out' ? texts['menu/not-signed-in'] : filled(templates[link], { server });
  return (
    <Pressable class={styles['link']} label={words} marks={marks} onActivate={onServer}>
      <span aria-hidden="true" class={styles['dot']} />
      <span class={styles['link-words']} title={words}>
        {words}
      </span>
    </Pressable>
  );
};

export { LinkButton };
