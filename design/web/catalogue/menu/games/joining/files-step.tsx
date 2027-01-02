// The step of a game for which this computer lacks a map or mods: they come part by part, and the next step follows by itself.
import type { JSX } from 'preact';
import { useCallback, useEffect, useMemo, useState } from 'preact/hooks';
import { FilesWindow } from '#parts/widgets/dialogs/files-window/files-window.tsx';
import { lackedFor } from './step-of-joining.ts';
import type { StepOfJoining } from './step-of-joining.ts';

const ALL = 100;
const PART = 4;
/** How long one part of the files takes, in milliseconds. */
const PART_TIME = 80;

const FilesStep = ({ game, onClose, onNext }: StepOfJoining): JSX.Element => {
  const [percent, setPercent] = useState(0);
  const items = useMemo(() => lackedFor(game), [game]);
  const get = useCallback((): void => {
    setPercent(PART);
  }, []);
  useEffect(() => {
    const goOn = (): void => {
      if (percent >= ALL) {
        onNext();
      } else {
        setPercent(percent + PART);
      }
    };
    const timer = percent === 0 ? undefined : setTimeout(goOn, PART_TIME);
    return (): void => {
      clearTimeout(timer);
    };
  }, [onNext, percent]);
  return <FilesWindow game={game.title} items={items} onClose={onClose} onGet={get} percent={percent} />;
};

export { FilesStep };
