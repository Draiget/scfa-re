// The step of a closed game: its password. A wrong one is said, and the next letter takes that back.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { PasswordWindow } from '#parts/widgets/dialogs/password-window/password-window.tsx';
import type { StepOfJoining } from './step-of-joining.ts';

const PasswordStep = ({ game, onClose, onNext }: StepOfJoining): JSX.Element => {
  const [value, setValue] = useState('');
  const [isWrong, setWrong] = useState(false);
  const change = useCallback((text: string): void => {
    setValue(text);
    setWrong(false);
  }, []);
  const join = useCallback((): void => {
    if (value === game.password) {
      onNext();
    } else {
      setWrong(true);
    }
  }, [game.password, onNext, value]);
  return (
    <PasswordWindow game={game.title} onChange={change} onClose={onClose} onJoin={join} value={value} wrong={isWrong} />
  );
};

export { PasswordStep };
