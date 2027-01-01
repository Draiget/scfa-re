// The scale of the picked size as a slider: each step makes the picture larger by the same part, and 100% is one of them.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { ENDS, scaleAt, shownPlaceOf } from '#preview/screen/canvas/slide.ts';
import { percentOf } from '#preview/screen/real-size/reckoned/scale.ts';

interface ScaleSliderProperties {
  readonly onScale: (scale: number) => void;
  readonly scale: number;
}

const ScaleSlider = ({ onScale, scale }: ScaleSliderProperties): JSX.Element => {
  const slide = useCallback(
    ({ currentTarget }: { readonly currentTarget: { readonly value: string } }): void => {
      onScale(scaleAt(Number(currentTarget.value)));
    },
    [onScale],
  );
  return (
    <input
      aria-label="scale"
      aria-valuetext={percentOf(scale)}
      max={ENDS.last}
      min={ENDS.first}
      onInput={slide}
      type="range"
      value={shownPlaceOf(scale)}
    />
  );
};

export { ScaleSlider };
