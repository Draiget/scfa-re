// FormRow: one field of the host window, with its caption and the explanation under the field.
import type { JSX, VNode } from 'preact';
import type { FormRowProperties } from '#generated/components/input/form-row.ts';
import styles from './form-row.module.css';

type Piece = VNode | boolean | string | undefined;

interface Around extends FormRowProperties {
  readonly children?: Piece | readonly Piece[];
}

const FormRow = ({ caption, children, explanation }: Around): JSX.Element => (
  <span class={styles['frame']}>
    <span class={styles['row']}>
      <span class={styles['caption']} title={caption}>
        {caption}
      </span>
      <span class={styles['field']}>{children}</span>
    </span>
    <span class={styles['note']} title={explanation}>
      {explanation}
    </span>
  </span>
);

export { FormRow };
