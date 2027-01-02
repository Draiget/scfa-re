// The frame with the page of a screen, for the hands of whoever looks at it.
import type { JSX } from 'preact';
import type { Options } from '#preview/address/address.ts';
import { useStage } from './use-stage.ts';

interface StageFrameProperties {
  readonly options: Options;
  /** The address of the page that draws a screen. */
  readonly stage: string;
  readonly title: string;
}

const StageFrame = ({ options, stage, title }: StageFrameProperties): JSX.Element => {
  const { frame, onLoad, src } = useStage(stage, options);
  return (
    <iframe
      class="preview-page"
      onLoad={onLoad}
      ref={frame}
      sandbox="allow-forms allow-scripts"
      src={src}
      title={title}
    />
  );
};

export { StageFrame };
