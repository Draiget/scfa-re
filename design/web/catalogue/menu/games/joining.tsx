// The steps between Join and the room: the password, what this computer lacks, and the links to the others. Each one is
// Left out where the game does not need it.
import type { JSX } from 'preact';
import { useCallback, useEffect, useState } from 'preact/hooks';
import { joinRoom, observeRoom } from '#catalogue/go-to.ts';
import { FilesWindow } from '#parts/widgets/dialogs/files-window/files-window.tsx';
import { JoiningWindow } from '#parts/widgets/dialogs/joining-window/joining-window.tsx';
import { PasswordWindow } from '#parts/widgets/dialogs/password-window/password-window.tsx';
import { mapOfGame } from './known-of-game.ts';
import type { OpenGame } from './open-games.ts';

interface Around {
  readonly game: OpenGame;
  readonly observing: boolean;
  readonly onClose: () => void;
}

interface Step extends Around {
  readonly onNext: () => void;
}

const ALL = 100;
const PART = 4;
/** How long one part of the files takes, and the links, in milliseconds. */
const PART_TIME = 80;
const LINK_TIME = 1800;

const itemsOf = (game: OpenGame): ComponentPropsItems => [
  ...(game.mapMissing ? [{ kind: 'map' as const, name: mapOfGame(game).name, size: '14 MB' }] : []),
  ...game.mods.map((name) => ({ kind: 'mod' as const, name })),
];

type ComponentPropsItems = Parameters<typeof FilesWindow>[0]['items'];

const Password = ({ game, onClose, onNext }: Step): JSX.Element => {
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

const Files = ({ game, onClose, onNext }: Step): JSX.Element => {
  const [percent, setPercent] = useState(0);
  const get = useCallback((): void => {
    setPercent(PART);
  }, []);
  useEffect(() => {
    if (percent === 0) {
      return;
    }
    const timer = setTimeout(() => {
      if (percent >= ALL) {
        onNext();
      } else {
        setPercent(percent + PART);
      }
    }, PART_TIME);
    return (): void => {
      clearTimeout(timer);
    };
  }, [onNext, percent]);
  return <FilesWindow game={game.title} items={itemsOf(game)} onClose={onClose} onGet={get} percent={percent} />;
};

const Linking = ({ game, observing, onClose }: Around): JSX.Element => {
  useEffect(() => {
    const timer = setTimeout(() => {
      onClose();
      (observing ? observeRoom : joinRoom)();
    }, LINK_TIME);
    return (): void => {
      clearTimeout(timer);
    };
  }, [observing, onClose]);
  return <JoiningWindow game={game.title} onBack={onClose} onObserve={onClose} onStop={onClose} />;
};

const stepsOf = (game: OpenGame): readonly ((step: Step) => JSX.Element)[] => [
  ...(game.password === undefined ? [] : [Password]),
  ...(itemsOf(game).length === 0 ? [] : [Files]),
  Linking,
];

const Joining = (given: Around): JSX.Element => {
  const [step, setStep] = useState(0);
  const next = useCallback((): void => {
    setStep((before) => before + 1);
  }, []);
  const Shown = stepsOf(given.game)[step] ?? Linking;
  return <Shown {...given} onNext={next} />;
};

export { Joining };
