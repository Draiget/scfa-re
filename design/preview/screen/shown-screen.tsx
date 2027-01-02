// A screen that is ready: it fills the window, or stands in the frame of the picked device.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { Options } from '#preview/address/address.ts';
import type { ShownScreen } from '#preview/design.ts';
import { PlacedScreen } from './canvas/placed-screen.tsx';
import { withoutRealSize } from './real-size/viewer/real-size-options.ts';
import type { Size } from './real-size/reckoned/sizes.ts';
import type { Shown } from './real-size/viewer/use-showing.ts';
import { SCREEN } from './screen-option.ts';
import { StageFrame } from './stage-frame.tsx';

interface ShownScreenOfProperties {
  readonly options: Options;
  readonly screen: ShownScreen;
  readonly shown: Shown;
  /** Where the upper left corner stands on the canvas. */
  readonly start: Size;
  /** The address of the page that draws a screen. */
  readonly stage: string;
}

const ShownScreenOf = ({
  options,
  screen: { id, name },
  shown,
  start,
  stage,
}: ShownScreenOfProperties): JSX.Element => {
  const chosen = useMemo(
    () => ({ ...withoutRealSize(options), [SCREEN]: shown.screen.id, page: id }),
    [id, options, shown.screen.id],
  );
  return (
    <PlacedScreen shown={shown} start={start}>
      <StageFrame options={chosen} stage={stage} title={name} />
    </PlacedScreen>
  );
};

export { ShownScreenOf };
