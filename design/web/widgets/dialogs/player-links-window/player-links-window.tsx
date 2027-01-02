// PlayerLinksWindow: who is linked, and how.
import type { JSX } from 'preact';
import type { PlayerLinksWindowProperties } from '#generated/widgets/dialogs/player-links-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { LinkRow } from './link-row.tsx';
import type { Link } from './link-row.tsx';
import styles from './player-links-window.module.css';

type Around = Omit<PlayerLinksWindowProperties, 'onRelink'> & {
  /** Every other player, in their order. */
  readonly links: readonly Link[];
  /** Called with the name of the player, so whoever placed the window links them again. */
  readonly onRelink: (name: string) => void;
};

const PlayerLinksWindow = ({ links, onClose, onRelink }: Around): JSX.Element => (
  <Window
    className={styles['frame']}
    note={texts['people/links-note']}
    onClose={onClose}
    title={texts['people/links-title']}
  >
    <div class={styles['list']}>
      {links.map((link) => (
        <LinkRow key={link.name} link={link} onRelink={onRelink} />
      ))}
    </div>
  </Window>
);

export { PlayerLinksWindow };
export type { Link, LinkKind } from './link-row.tsx';
