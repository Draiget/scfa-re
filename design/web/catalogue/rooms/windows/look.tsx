// The look of the room for this player alone. Here it keeps what was chosen only while its window is open.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { nothing } from '#catalogue/sample.ts';
import { RoomLook } from '#parts/widgets/dialogs/room-look/room-look.tsx';

interface LookProps {
  readonly onClose: () => void;
}

const SNOW = 40;
const TEXT_SIZE = 15;

const useTurned = (at: boolean): readonly [boolean, () => void] => {
  const [is, setIs] = useState(at);
  const turn = useCallback((): void => {
    setIs((before) => !before);
  }, []);
  return [is, turn];
};

const LookOfRoom = ({ onClose }: LookProps): JSX.Element => {
  const [back, setBack] = useState('map');
  const [snow, setSnow] = useState(SNOW);
  const [textSize, setTextSize] = useState(TEXT_SIZE);
  const [names, turnNames] = useTurned(true);
  const [stretch, turnStretch] = useTurned(true);
  const [inWindow, turnWindow] = useTurned(false);
  return (
    <RoomLook
      back={back}
      names={names}
      onBack={setBack}
      onChatText={setTextSize}
      onClassic={nothing}
      onClose={onClose}
      onNames={turnNames}
      onNews={nothing}
      onSnowflakes={setSnow}
      onStretch={turnStretch}
      onWindow={turnWindow}
      snow={snow}
      stretch={stretch}
      textSize={textSize}
      window={inWindow}
    />
  );
};

export { LookOfRoom };
