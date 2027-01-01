// ObserversWindow: who only looks on, and sending them away.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/observers-window.ts';
import type { ObserversWindowProperties } from '#generated/widgets/dialogs/observers-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { ObserverRow } from './observer-row.tsx';
import type { Observer } from './observer-row.tsx';
import styles from './observers-window.module.css';

type Around = Omit<ObserversWindowProperties, 'onMessage' | 'onRemove'> & {
  /** Called with the name of the observer, so whoever placed the window writes to them alone. */
  readonly onMessage: (name: string) => void;
  /** Called with the name of the observer, so whoever placed the window sends them out of the room. */
  readonly onRemove: (name: string) => void;
  /** The observers, in their order. */
  readonly observers: readonly Observer[];
};

const ObserversWindow = ({ observers, onClose, onMessage, onRemove, own = first.own }: Around): JSX.Element => (
  <Window
    className={styles['frame']}
    onClose={onClose}
    sentence={texts['people/observers-sentence']}
    title={texts['players/observers']}
  >
    <div class={styles['list']}>
      {observers.map((observer) => (
        <ObserverRow key={observer.name} observer={observer} onMessage={onMessage} onRemove={onRemove} own={own} />
      ))}
      {observers.length === 0 && <p class={styles['none']}>{texts['people/nobody-observes']}</p>}
    </div>
  </Window>
);

export { ObserversWindow };
export type { Observer } from './observer-row.tsx';
