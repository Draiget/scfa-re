// A screen as a card: one that is ready is seen at work, and in the place of every other stands how far it is.
import type { JSX } from 'preact';
import type { Design, ShownScreen } from '#preview/design.ts';
import { SCREENS } from '#preview/list/entries.ts';
import { stateOf } from '#preview/screen/state/state-of-screen.ts';
import { Stub } from '#preview/screen/state/stub.tsx';
import { PageCard } from './page-card.tsx';
import { ScreenPicture } from './screen-picture.tsx';

interface ScreenCardProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly screen: ShownScreen;
}

const WINDOW = 'window';

const ScreenCard = ({ design, options, screen }: ScreenCardProperties): JSX.Element => {
  const { id, isDrawn, kind, name, says } = screen;
  return (
    <PageCard kind={kind === WINDOW ? 'Window' : undefined} name={name} path={`${SCREENS}/${id}`} says={says}>
      {isDrawn ? (
        <ScreenPicture design={design} options={options} screen={screen} />
      ) : (
        <Stub state={stateOf(screen) ?? 'Not done'} />
      )}
    </PageCard>
  );
};

export { ScreenCard };
