// KickWindow: asks once before a player is removed, with the reason the player reads.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { KickWindowProperties } from '#generated/widgets/dialogs/kick-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './kick-window.module.css';

type Around = KickWindowProperties & {
  /** Called with the reason as written, so whoever placed it keeps it for the removed player to read. */
  readonly onChange?: ((text: string) => void) | undefined;
};

const KickWindow = ({ name, onChange, onClose, onKick, value }: Around): JSX.Element => {
  const foot = useMemo(() => <Button kind="leave" label={texts['players/remove']} onActivate={onKick} />, [onKick]);
  return (
    <Window
      className={styles['frame']}
      cancel={texts['menu-games/cancel']}
      foot={foot}
      onClose={onClose}
      sentence={texts['people/kick-sentence']}
      title={filled(texts['people/kick-title'], { name })}
    >
      <Field hint={texts['people/reason-hint']} label={texts['people/reason-hint']} onChange={onChange} value={value} />
    </Window>
  );
};

export { KickWindow };
