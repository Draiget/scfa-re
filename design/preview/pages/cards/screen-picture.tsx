// A drawn screen at work, on the picked device, as the picture of a card.
import type { JSX } from 'preact';
import type { Design, ShownScreen } from '#preview/design.ts';
import { Device } from '#preview/screen/device.tsx';
import { withoutRealSize } from '#preview/screen/real-size/viewer/real-size-options.ts';
import { SCREEN } from '#preview/screen/screen-option.ts';
import { usePickedScreen } from '#preview/screen/this-screen/use-this-screen.ts';
import { useStage } from '#preview/screen/use-stage.ts';

interface ScreenPictureProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly screen: ShownScreen;
}

const ScreenPicture = ({ design, options, screen: { id, name } }: ScreenPictureProperties): JSX.Element => {
  const picked = usePickedScreen(design.sizes, options);
  const { frame, onLoad, src } = useStage(design.stage, {
    ...withoutRealSize(options),
    ...design.atRest,
    [SCREEN]: picked.id,
    page: id,
  });
  return (
    <div class="preview-small-room">
      <Device screen={picked}>
        <iframe
          class="preview-page"
          loading="lazy"
          onLoad={onLoad}
          ref={frame}
          sandbox="allow-scripts"
          src={src}
          title={name}
        />
      </Device>
    </div>
  );
};

export { ScreenPicture };
