// The panel beside a screen that is shown: what is said about it, its neighbours, and the tools for which the bar has no room.
import type { ComponentProps, JSX } from 'preact';
import { Neighbours } from '#preview/areas/neighbours.tsx';
import type { Options } from '#preview/address/address.ts';
import type { Entry } from '#preview/list/entries.ts';
import { AboutThisScreen } from '#preview/screen/this-screen/about-this-screen.tsx';
import { Toolbar } from '#preview/toolbar/toolbar.tsx';
import { CRAMPED, useMedia } from '#preview/use-media.ts';
import { AboutScreen } from './about-screen.tsx';
import { AboutSize } from './about-size.tsx';

interface StagePanelProperties
  extends Omit<ComponentProps<typeof AboutScreen>, 'children' | 'options'>,
    ComponentProps<typeof AboutSize> {
  readonly options: Options;
  readonly trail: readonly Entry[];
}

const StagePanel = ({ design, id, onPick, options, screen, shown, trail }: StagePanelProperties): JSX.Element => {
  const isCramped = useMedia(CRAMPED);
  return (
    <AboutScreen design={design} id={id} onPick={onPick} options={options} screen={screen}>
      {isCramped ? <Toolbar design={design} onPick={onPick} options={options} /> : undefined}
      {shown.isFilled ? <AboutThisScreen on={shown.thisScreen} /> : <AboutSize shown={shown} />}
      <Neighbours trail={trail} />
    </AboutScreen>
  );
};

export { StagePanel };
