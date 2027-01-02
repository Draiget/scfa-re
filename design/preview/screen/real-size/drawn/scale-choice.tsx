// In the bar of every screen: how large the picked size is drawn. All of it is seen, or each of its pixels is one, or it is as
// Large as the thing, or anything between; and beside it the scale that it has now.
import './scale-choice.css';
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { percentOf } from '#preview/screen/real-size/reckoned/scale.ts';
import type { Wish } from '#preview/screen/real-size/reckoned/showing.ts';
import type { Shown } from '#preview/screen/real-size/viewer/use-showing.ts';
import { SCREEN } from '#preview/screen/screen-option.ts';
import type { Pick } from '#preview/toolbar/pick.ts';
import { ScaleButton } from './scale-button.tsx';
import { ScaleSlider } from './scale-slider.tsx';

interface ScaleChoiceProperties {
  readonly onPick: Pick;
  readonly shown: Shown;
}

const WAYS: readonly { readonly name: string; readonly says: string; readonly wish: Wish }[] = [
  { name: 'Fit', says: 'All of the picked size, as large as the window has room for', wish: 'fit' },
  { name: '100%', says: 'One pixel of the picked size is one pixel of your screen', wish: 1 },
  { name: 'Real size', says: 'As large as the device is when it stands before you', wish: 'real' },
];

const SAYS = {
  filled:
    'How many pixels of your screen one unit of the game has in this window, as in the game itself. A window smaller than every screen of the device shows the page smaller',
  picked: 'How many pixels of your screen one pixel of the picked size has, across and down',
} as const;

const ScaleChoice = ({
  onPick,
  shown: { isFilled, onWish, scale, screen, wish },
}: ScaleChoiceProperties): JSX.Element => {
  // A window that is filled has no pixels of its own; the usual size of its device is meant.
  const pickSize = useCallback((): void => {
    if (isFilled) {
      onPick(SCREEN, screen.id);
    }
  }, [isFilled, onPick, screen]);
  const change = useCallback(
    (next: Wish): void => {
      if (next !== 'fit') {
        pickSize();
      }
      onWish(next);
    },
    [onWish, pickSize],
  );
  return (
    <div class="preview-scale">
      <fieldset aria-label="scale" class="preview-segments">
        {WAYS.map((way) => (
          <ScaleButton
            isPicked={way.wish === wish}
            key={way.wish}
            name={way.name}
            onPick={change}
            says={way.says}
            wish={way.wish}
          />
        ))}
      </fieldset>
      <ScaleSlider onScale={change} scale={scale} />
      <output aria-label="Scale now" title={isFilled ? SAYS.filled : SAYS.picked}>
        {percentOf(scale)}
      </output>
    </div>
  );
};

export { ScaleChoice };
