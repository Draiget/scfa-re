// PasswordWindow: the name of a game that has a password, the field for it, and the line that says when it is wrong.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/password-window.ts';
import type { PasswordWindowProperties } from '#generated/widgets/dialogs/password-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './password-window.module.css';

interface Around extends PasswordWindowProperties {
  /** Called with the password as written, so whoever placed it keeps it and enables Join. */
  readonly onChange?: ((text: string) => void) | undefined;
}

const PasswordWindow = ({ game, onChange, onClose, onJoin, value, wrong = first.wrong }: Around): JSX.Element => {
  const isUnwritten = value === undefined || value.trim() === '';
  const foot = useMemo(
    () => <Button disabled={isUnwritten} kind="main" label={texts['menu-games/join']} lit onActivate={onJoin} />,
    [isUnwritten, onJoin],
  );
  const submit = useCallback(
    (event: Pick<Event, 'preventDefault'>): void => {
      event.preventDefault();
      if (!isUnwritten) {
        onJoin();
      }
    },
    [isUnwritten, onJoin],
  );
  return (
    <Window
      className={styles['frame']}
      cancel={texts['menu-games/cancel']}
      foot={foot}
      onClose={onClose}
      title={filled(texts['menu-games/has-password'], { game })}
    >
      <form onSubmit={submit}>
        <Field
          hint={texts['games/password']}
          label={texts['games/password']}
          onChange={onChange}
          value={value}
          wrong={wrong}
        />
      </form>
      <p
        class={styles['wrong']}
        role={wrong ? 'alert' : undefined}
        title={wrong ? texts['menu-games/wrong-password'] : undefined}
      >
        {wrong ? texts['menu-games/wrong-password'] : ''}
      </p>
    </Window>
  );
};

export { PasswordWindow };
