// HostRatingFields: from and to, the rating asked for, side by side in one cell.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Field } from '#parts/components/input/field/field.tsx';
import styles from './host-window.module.css';

interface Around {
  /** Called with the new words on each keystroke. */
  readonly onRatingFrom?: ((text: string) => void) | undefined;
  readonly onRatingTo?: ((text: string) => void) | undefined;
  /** The rating asked for, from, as written. */
  readonly ratingFrom: string;
  /** The rating asked for, to, as written. */
  readonly ratingTo: string;
}

const HostRatingFields = ({ onRatingFrom, onRatingTo, ratingFrom, ratingTo }: Around): JSX.Element => (
  <span class={styles['two-fields']}>
    <Field
      hint={texts['menu-games/from']}
      label={texts['menu-games/from']}
      onChange={onRatingFrom}
      value={ratingFrom}
    />
    <Field hint={texts['menu-games/to']} label={texts['menu-games/to']} onChange={onRatingTo} value={ratingTo} />
  </span>
);

export { HostRatingFields };
