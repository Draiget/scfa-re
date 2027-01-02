// The toolbar above a part or a screen: only what changes the picture. Each choice has its own place, the same on every page.
import './toolbar.css';
import type { JSX } from 'preact';
import type { Design } from '#preview/design.ts';
import { wishIn } from '#preview/screen/real-size/viewer/real-size-options.ts';
import { FILL, SCREEN } from '#preview/screen/screen-option.ts';
import { usePickedScreen, useThisScreen } from '#preview/screen/this-screen/use-this-screen.ts';
import { ButtonPicker } from './button-picker.tsx';
import { DevicePicker } from './device-picker.tsx';
import type { Pick } from './pick.ts';
import { Picker } from './picker.tsx';
import { SizeList } from './size-list.tsx';

interface ToolbarProperties {
  readonly design: Design;
  readonly onPick: Pick;
  readonly options: Readonly<Record<string, string>>;
}

const Toolbar = ({ design, onPick, options }: ToolbarProperties): JSX.Element => {
  const picked = options[SCREEN] ?? FILL;
  const thisScreen = useThisScreen(design.sizes);
  const screen = usePickedScreen(design.sizes, options);
  return (
    <div aria-label="What the picture shows" class="preview-tools" role="toolbar">
      <div class="preview-tool" data-tool="choices">
        {design.choices.map((choice) =>
          choice.buttons === undefined ? (
            <Picker choice={choice} key={choice.id} onPick={onPick} picked={options[choice.id] ?? ''} />
          ) : (
            <ButtonPicker
              buttons={choice.buttons}
              choice={choice}
              key={choice.id}
              onPick={onPick}
              picked={options[choice.id] ?? ''}
            />
          ),
        )}
      </div>
      <div class="preview-tool" data-tool="screen">
        <DevicePicker
          fills={thisScreen.device}
          isFilling={wishIn(options) === 'fit'}
          onPick={onPick}
          picked={screen}
          sizes={design.sizes}
        />
        <SizeList device={screen.device} onPick={onPick} picked={picked} sizes={design.sizes} thisScreen={thisScreen} />
      </div>
    </div>
  );
};

export { Toolbar };
