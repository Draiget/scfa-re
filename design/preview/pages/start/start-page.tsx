// The first page: what this is, and large what is to be looked at: the screens that are done, at work, and the map of all.
import './start-page.css';
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { Area } from '#preview/areas/areas.ts';
import type { Design } from '#preview/design.ts';
import { ScreenCard } from '#preview/pages/cards/screen-card.tsx';
import { StartMap } from './start-map.tsx';
import { StartWays } from './start-ways.tsx';

interface StartPageProperties {
  readonly areas: readonly Area[];
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
}

/** The area that is shown by a picture of its page; it stands with the screens, and the others in a row below. */
const MAP = 'screen-map';

const START = '';

const StartPage = ({ areas, design, options }: StartPageProperties): JSX.Element => {
  const map = areas.find(({ key }) => key === MAP);
  const done = design.screens.filter(({ isDrawn }) => isDrawn);
  const others = useMemo(() => areas.filter(({ key, path }) => key !== MAP && path !== START), [areas]);
  return (
    <div class="preview-start">
      <header class="preview-start-head">
        <h1 tabIndex={-1}>{design.title}</h1>
        <p>{design.says}</p>
      </header>
      <ul class="preview-start-large">
        {done.map((screen) => (
          <ScreenCard design={design} key={screen.id} options={options} screen={screen} />
        ))}
        {map === undefined ? undefined : <StartMap area={map} design={design} />}
      </ul>
      <StartWays areas={others} />
    </div>
  );
};

export { StartPage };
