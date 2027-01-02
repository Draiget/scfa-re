// The second bar of a screen, from the general to the particular: which screen it is, what it is built of and can be, for which
// Side and device it is shown, and how large. A small window has the tools in the panel instead.
import type { ComponentProps, JSX } from 'preact';
import { Trail } from '#preview/areas/trail.tsx';
import { ListButton } from '#preview/list/list-button.tsx';
import type { Entry } from '#preview/list/entries.ts';
import { ScaleChoice } from '#preview/screen/real-size/drawn/scale-choice.tsx';
import { Toolbar } from '#preview/toolbar/toolbar.tsx';
import { CRAMPED, useMedia } from '#preview/use-media.ts';
import { ModePick } from './mode-pick.tsx';
import { PartWays } from './part-ways.tsx';
import { StageHead } from './stage-head.tsx';

interface StageBarProperties
  extends ComponentProps<typeof Toolbar>,
    Pick<ComponentProps<typeof ScaleChoice>, 'shown'>,
    Pick<ComponentProps<typeof StageHead>, 'about' | 'isOpen'>,
    Pick<ComponentProps<typeof PartWays>, 'screen'> {
  readonly trail: readonly Entry[];
}

const StageBar = ({
  about,
  design,
  isOpen,
  onPick,
  options,
  screen,
  shown,
  trail,
}: StageBarProperties): JSX.Element => {
  const isCramped = useMedia(CRAMPED);
  return (
    <div class="preview-bar">
      <ListButton />
      <Trail isHead trail={trail} />
      {isCramped ? undefined : (
        <>
          <PartWays parts={design.parts} screen={screen} />
          {screen.modes.map((mode) => (
            <ModePick key={mode.id} mode={mode} onPick={onPick} picked={options[mode.id]} />
          ))}
          <Toolbar design={design} onPick={onPick} options={options} />
        </>
      )}
      <ScaleChoice onPick={onPick} shown={shown} />
      <StageHead about={about} isOpen={isOpen} onPick={onPick} />
    </div>
  );
};

export { StageBar };
