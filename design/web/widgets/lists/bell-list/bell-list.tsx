// BellList: the notices behind the bell, in the order they came, in a window over the page.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/lists/bell-list.ts';
import type { BellListProperties } from '#generated/widgets/lists/bell-list.ts';
import { texts } from '#generated/foundations/values.ts';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { BellNotice } from './bell-notice.tsx';
import type { Notice } from './bell-notice.tsx';
import styles from './bell-list.module.css';

type Around = Omit<BellListProperties, 'onAction'> & {
  /** The notices, in the order they came. */
  readonly notes: readonly Notice[];
  /** Called with the value of a notice, so whoever placed the list does what it offers. */
  readonly onAction: (value: string) => void;
};

const BellList = ({ leaving = first.leaving, notes, onAction, onClose }: Around): JSX.Element => (
  <Window leaving={leaving} onClose={onClose} title={texts['menu/notifications']}>
    <div class={styles['list']}>
      {notes.map((note) => (
        <BellNotice key={note.value} note={note} onAction={onAction} />
      ))}
    </div>
  </Window>
);

export { BellList };
export type { Notice } from './bell-notice.tsx';
