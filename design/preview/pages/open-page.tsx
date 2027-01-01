// A page other than the first one: a screen that is ready at work, or a text.
import type { ComponentProps, JSX } from 'preact';
import { StagePage } from './screen/stage-page.tsx';
import { TextPage } from './text-page.tsx';

const OpenPage = ({ address, areas, design, onPick, page, trail }: ComponentProps<typeof TextPage>): JSX.Element => {
  const screen = page.kind === 'screen' ? page.screen : undefined;
  return screen?.isDrawn === true ? (
    <StagePage address={address} design={design} onPick={onPick} screen={screen} trail={trail} />
  ) : (
    <TextPage address={address} areas={areas} design={design} onPick={onPick} page={page} trail={trail} />
  );
};

export { OpenPage };
