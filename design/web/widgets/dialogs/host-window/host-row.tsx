// HostRow: the name of a field beside its field, in the columns of the form.
import type { ComponentChild, JSX } from 'preact';
import styles from './host-window.module.css';

interface Around {
  readonly children?: ComponentChild | readonly ComponentChild[];
  /** The name of the field. Left out where the row is a note under another field. */
  readonly label?: string;
}

const HostRow = ({ children, label }: Around): JSX.Element => (
  <>
    <span aria-hidden={label === undefined || undefined} class={styles['label']} title={label}>
      {label}
    </span>
    {children}
  </>
);

export { HostRow };
