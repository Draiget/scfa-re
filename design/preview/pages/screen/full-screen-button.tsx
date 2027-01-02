// Gives a screen the whole screen of the viewer, and leads back from there. Where the browser cannot, there is no button.
import type { JSX } from 'preact';
import { useCallback, useContext } from 'preact/hooks';
import { RealSizeOfViewer } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';
import { SignOf } from '#preview/toolbar/sign.tsx';
import type { Sign } from '#preview/toolbar/sign.tsx';

/** Four corners: outwards to the whole screen, inwards back from it. */
const TAKE: Sign = { areas: [], box: 24, lines: ['M4 9V4h5M15 4h5v5M20 15v5h-5M9 20H4v-5'] };
const LEAVE: Sign = { areas: [], box: 24, lines: ['M9 4v5H4M20 9h-5V4M15 20v-5h5M4 15h5v5'] };

const FullScreenButton = (): JSX.Element | undefined => {
  const { onPlace, place } = useContext(RealSizeOfViewer);
  const isWhole = place === 'whole';
  const turn = useCallback((): void => {
    onPlace(isWhole ? 'page' : 'whole');
  }, [isWhole, onPlace]);
  const name = isWhole ? 'Leave full screen' : 'Full screen';
  return document.fullscreenEnabled ? (
    <button aria-label={name} class="preview-quiet" data-sign onClick={turn} title={name} type="button">
      <SignOf sign={isWhole ? LEAVE : TAKE} />
    </button>
  ) : undefined;
};

export { FullScreenButton };
