// One other player: how this computer reaches them.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-links-window.module.css';

/** How this computer reaches another player. */
type LinkKind = 'direct' | 'failed' | 'joining' | 'relay' | 'steam';

/** One other player of the room, and how this computer reaches them. */
interface Link {
  readonly kind: LinkKind;
  readonly name: string;
  /** How long a message takes, in milliseconds. Stands while the link stands. */
  readonly ping?: number | undefined;
}

const KIND_WORDS = {
  direct: 'people/link-direct',
  failed: 'people/link-failed',
  joining: 'people/link-joining',
  relay: 'people/link-relay',
  steam: 'people/link-steam',
} as const;

interface Given {
  readonly link: Link;
  /** Called with the name of the player, so whoever placed the window links them again. */
  readonly onRelink: (name: string) => void;
}

const LinkRow = ({ link, onRelink }: Given): JSX.Element => {
  const { kind, name, ping } = link;
  const relink = useCallback((): void => {
    onRelink(name);
  }, [name, onRelink]);
  const word = texts[KIND_WORDS[kind]];
  const note = ping === undefined ? word : filled(texts['people/link-ms'], { link: word, ping });
  return (
    <div class={styles['entry']}>
      <span class={styles['words']}>
        <span class={styles['name']} title={name}>
          {name}
        </span>
        <span class={`${styles['note'] ?? ''}${kind === 'failed' ? ` ${styles['bad'] ?? ''}` : ''}`} title={note}>
          {note}
        </span>
      </span>
      <Button kind="quiet" label={texts['people/relink']} onActivate={relink} size="small" />
    </div>
  );
};

export { LinkRow };
export type { Link, LinkKind };
