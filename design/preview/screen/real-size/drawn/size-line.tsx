// In which size a device is shown, and at most two ways to another one.
import type { JSX } from 'preact';
import { useContext } from 'preact/hooks';
import type { Showing } from '#preview/screen/real-size/reckoned/showing.ts';
import type { Place } from '#preview/screen/real-size/viewer/use-place.ts';
import { RealSizeOfViewer } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';
import type { RealSize } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';
import { WayButton } from './way-button.tsx';

interface SizeLineProperties {
  readonly says: string;
  readonly showing: Showing;
}

interface Way {
  readonly go: (real: RealSize) => void;
  readonly name: string;
}

const BACK: Way = {
  go: ({ onPlace }): void => {
    onPlace('page');
  },
  name: 'Back to the page',
};
const WHOLE: Way = {
  go: ({ onPlace }): void => {
    onPlace('whole');
  },
  name: 'Full screen',
};
const ALL: Way = {
  go: ({ onWish }): void => {
    onWish('fit');
  },
  name: 'Show all of it',
};

const waysFrom = ({ fitsWhole = false, isCut = false }: Showing, place: Place): readonly Way[] => {
  const isPage = place === 'page';
  return [...(isPage ? [] : [BACK]), ...(isCut && isPage && fitsWhole ? [WHOLE] : []), ...(isCut ? [ALL] : [])];
};

const SizeLine = ({ says, showing }: SizeLineProperties): JSX.Element => {
  const real = useContext(RealSizeOfViewer);
  return (
    <>
      <output>{says}</output>
      {waysFrom(showing, real.place).map(({ go, name }) => (
        <WayButton go={go} key={name} name={name} real={real} />
      ))}
    </>
  );
};

export { SizeLine };
