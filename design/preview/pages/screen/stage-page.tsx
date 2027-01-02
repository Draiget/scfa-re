// A screen that is ready: it has all the room below the bar, and everything that is said about it, its size too, stands in
// The panel beside it.
import type { JSX } from 'preact';
import { useCallback, useContext } from 'preact/hooks';
import type { Address } from '#preview/address/address.ts';
import { WaysOfViewer } from '#preview/address/ways.ts';
import type { Design, ShownScreen } from '#preview/design.ts';
import type { Entry } from '#preview/list/entries.ts';
import type { Opened } from '#preview/screen/canvas/told.ts';
import { useCanvas } from '#preview/screen/canvas/use-canvas.ts';
import { useShowing } from '#preview/screen/real-size/viewer/use-showing.ts';
import { ShownScreenOf } from '#preview/screen/shown-screen.tsx';
import type { Pick } from '#preview/toolbar/pick.ts';
import { ABOUT, OPEN } from './about-option.ts';
import { StageBar } from './stage-bar.tsx';
import { StagePanel } from './stage-panel.tsx';

interface StagePageProperties {
  readonly address: Address;
  readonly design: Design;
  readonly onPick: Pick;
  readonly screen: ShownScreen;
  readonly trail: readonly Entry[];
}

const PANEL = 'preview-about';

const StagePage = ({ address, design, onPick, screen, trail }: StagePageProperties): JSX.Element => {
  const { options } = address;
  const { room, shown } = useShowing(design.sizes, options);
  const { isFilled, onWish, room: has, scale, showing } = shown;
  const { go, hrefOf } = useContext(WaysOfViewer);
  const onOpen = useCallback(
    ({ options: own, path }: Opened): void => {
      if (path !== address.path) {
        go(hrefOf(path, own));
        return;
      }
      for (const [choice, answer] of Object.entries(own)) {
        onPick(choice, answer);
      }
    },
    [address.path, go, hrefOf, onPick],
  );
  const { isHeld, isMovable, start } = useCanvas(
    {
      isFilled,
      name: `${screen.id} ${shown.screen.id}`,
      onOpen,
      onScale: onWish,
      room: has,
      scale,
      size: showing.size,
    },
    room,
  );
  const isAbout = options[ABOUT] === OPEN;
  const picture = <ShownScreenOf options={options} screen={screen} shown={shown} stage={design.stage} start={start} />;
  const stage = (
    <div
      class="preview-room"
      data-filled={isFilled || undefined}
      data-held={isHeld || undefined}
      data-movable={isMovable || undefined}
      data-screen={shown.screen.id}
      ref={room}
    >
      {picture}
    </div>
  );
  return (
    <>
      <StageBar
        about={PANEL}
        design={design}
        isOpen={isAbout}
        onPick={onPick}
        options={options}
        screen={screen}
        shown={shown}
        trail={trail}
      />
      <main class="preview-main" data-stage>
        {stage}
      </main>
      {isAbout ? (
        <StagePanel
          design={design}
          id={PANEL}
          onPick={onPick}
          options={options}
          screen={screen}
          shown={shown}
          trail={trail}
        />
      ) : undefined}
    </>
  );
};

export { StagePage };
