// The steps between Join and the room: the password, what this computer lacks, and the links to the others. Each one is
// Left out where the game does not need it.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import type { OpenGame } from '#catalogue/menu/games/open-games.ts';
import { FilesStep } from './files-step.tsx';
import { LinkingStep } from './linking-step.tsx';
import { PasswordStep } from './password-step.tsx';
import { lackedFor } from './step-of-joining.ts';
import type { StepOfJoining, ToJoin } from './step-of-joining.ts';

const stepsOf = (game: OpenGame): readonly ((step: StepOfJoining) => JSX.Element)[] => [
  ...(game.password === undefined ? [] : [PasswordStep]),
  ...(lackedFor(game).length === 0 ? [] : [FilesStep]),
  LinkingStep,
];

const Joining = (given: ToJoin): JSX.Element => {
  const [step, setStep] = useState(0);
  const next = useCallback((): void => {
    setStep((before) => before + 1);
  }, []);
  return h(stepsOf(given.game)[step] ?? LinkingStep, { ...given, onNext: next });
};

export { Joining };
