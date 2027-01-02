// The inches of the viewer's own screen: typed, or measured with a card. They stay in his browser.
import './inch-tools.css';
import type { JSX } from 'preact';
import { useCallback, useContext, useState } from 'preact/hooks';
import { RealSizeOfViewer } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';
import { CardDialog } from './card-dialog.tsx';
import { InchField } from './inch-field.tsx';

const CARD = 'Measure with a card';
const OWN = {
  instead: 'inches',
  name: 'Your screen',
  says: 'The inches of the screen before you, from corner to corner. They stay in this browser',
} as const;

const OwnInches = (): JSX.Element => {
  const { onInches, own } = useContext(RealSizeOfViewer);
  const [isMeasuring, setMeasuring] = useState(false);
  const turnCard = useCallback((): void => {
    setMeasuring((before) => !before);
  }, []);
  return (
    <>
      <InchField inches={own.inches} instead={OWN.instead} name={OWN.name} onInches={onInches} says={OWN.says} />
      <button class="preview-link" onClick={turnCard} type="button">
        {CARD}
      </button>
      {isMeasuring ? <CardDialog onClose={turnCard} onInches={onInches} own={own} /> : undefined}
    </>
  );
};

export { OwnInches };
