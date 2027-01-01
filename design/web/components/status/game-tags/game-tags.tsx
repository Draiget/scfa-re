// GameTags: what is special about a game, in one row. A lock stands alone where the room asks for a password.
import type { JSX } from 'preact';
import { first } from '#generated/components/status/game-tags.ts';
import type { GameTagsProperties } from '#generated/components/status/game-tags.ts';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import { Tag } from '#parts/components/status/tag/tag.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './game-tags.module.css';

const GameTags = ({
  clientServer = first.clientServer,
  featured,
  friend = first.friend,
  locked = first.locked,
  modCount,
  modName,
}: GameTagsProperties): JSX.Element => {
  const labels: string[] = friend ? [texts['games/friend']] : [];
  if (clientServer) {
    labels.push(texts['games/client-server']);
  }
  if (featured !== undefined) {
    labels.push(featured);
  }
  if (modCount !== undefined && modCount > 0) {
    labels.push(
      modCount === 1 && modName !== undefined ? modName : filled(texts['games/mods-count'], { count: modCount }),
    );
  }
  return (
    <span class={styles['frame']} title={labels.length > 0 ? labels.join(', ') : undefined}>
      {locked && (
        <span class={styles['lock']} role="img" aria-label={texts['games/password']} title={texts['games/password']}>
          <Drawing class={styles['sign']} drawn={icons.action.lock} />
        </span>
      )}
      {friend && <Tag label={texts['games/friend']} />}
      {clientServer && <Tag label={texts['games/client-server']} />}
      {featured !== undefined && <Tag label={featured} />}
      {modCount !== undefined &&
        modCount > 0 &&
        (modCount === 1 && modName !== undefined ? (
          <Tag label={modName} />
        ) : (
          <Tag label={filled(texts['games/mods-count'], { count: modCount })} />
        ))}
    </span>
  );
};

export { GameTags };
