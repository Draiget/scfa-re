// A screen at its place: over all the room, or in its device on the canvas. Both are the same elements, as a page whose frame
// Is taken out of the document is loaded anew. The empty picture carries a size into the style sheet, as no style is written by a
// Program: over all the room how many units the page has in it, on the canvas the place, as it ends where the canvas ends.
import type { JSX, VNode } from 'preact';
import { Device } from '#preview/screen/device.tsx';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import type { Shown } from '#preview/screen/real-size/viewer/use-showing.ts';
import './canvas.css';
import '#preview/screen/filled-screen.css';

interface PlacedScreenProperties {
  /** The frame with the page. */
  readonly children: VNode;
  readonly shown: Pick<Shown, 'isFilled' | 'room' | 'screen' | 'showing' | 'units'>;
  /** Where the upper left corner of the picture stands on the canvas, in page pixels. */
  readonly start: Size;
}

const PlacedScreen = ({
  children,
  shown: { isFilled, room, screen, showing, units },
  start,
}: PlacedScreenProperties): JSX.Element => {
  const carried = isFilled ? units : { across: room.across - start.across, down: room.down - start.down };
  return (
    <div class={isFilled ? 'preview-filled' : 'preview-placed'}>
      <svg aria-hidden="true" height={carried.down} width={carried.across} />
      <Device isFilled={isFilled} screen={screen} size={isFilled ? undefined : showing.size}>
        {children}
      </Device>
    </div>
  );
};

export { PlacedScreen };
