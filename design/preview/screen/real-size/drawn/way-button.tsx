// A button of the line above a screen, which leads to another size or place.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { RealSize } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';

interface WayButtonProperties {
  readonly go: (real: RealSize) => void;
  readonly name: string;
  readonly real: RealSize;
}

const WayButton = ({ go, name, real }: WayButtonProperties): JSX.Element => {
  const press = useCallback((): void => {
    go(real);
  }, [go, real]);
  return (
    <button class="preview-quiet" onClick={press} type="button">
      {name}
    </button>
  );
};

export { WayButton };
