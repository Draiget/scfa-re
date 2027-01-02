// Panel: a plate of the screen. What stands on it comes from whoever places it.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/primitives/surfaces/panel.ts';
import type { PanelProperties } from '#generated/primitives/surfaces/panel.ts';
import styles from './panel.module.css';

type Piece = VNode | boolean | string | undefined;

interface Around extends PanelProperties {
  readonly children?: Piece | readonly Piece[];
}

const Panel = ({ children, kind = first.kind, label }: Around): JSX.Element => (
  <section aria-label={label} class={styles['frame']} data-kind={kind}>
    {children}
  </section>
);

export { Panel };
